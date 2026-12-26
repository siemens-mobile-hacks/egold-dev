import assert from "node:assert/strict";
import test from "node:test";
import { readTest, upload } from "./boot.ts";

function serial(...replies: number[]) {
	const packets: string[] = [];
	const signals: unknown[] = [];
	return {
		packets,
		signals,
		async write(data: Uint8Array | string) {
			packets.push(Buffer.from(data).toString("hex"));
		},
		async readByte() {
			return replies.shift() ?? -1;
		},
		async drain() {},
		async setSignals(value: unknown) {
			signals.push(value);
		},
	};
}

const loader = Buffer.from([0xa5, 0x5a, 0xa5, 0xa5]); // diswdt
const image = Buffer.alloc(257);
image[256] = 0x42;

test("retry sync, send LEN8 and LEN16 frames, preserve immediate test output", async () => {
	const port = serial(-1, 0xa0, 0xa5, 0xa6, 0xa5, 0x41, 0x0a, 0);
	await upload(port, loader, image);
	assert.deepEqual(port.packets, ["55", "55", "04a55aa5a5ff", "0101" + "00".repeat(256) + "4242"]);
	const output: Buffer[] = [];
	assert.equal(await readTest(port, line => output.push(line)), 1);
	assert.deepEqual(output, [Buffer.from("A\n")]);
});

test("do not transmit application when RAM initialization fails", async () => {
	const port = serial(0xa0, 0xa5, 0x5a);
	await assert.rejects(upload(port, loader, image), /RAM initialization/);
	assert.equal(port.packets.length, 2);
});

test("reject truncated test result and corrupted application", async () => {
	await assert.rejects(readTest(serial(...Buffer.from("1..1\n")), () => {}), /timed out/);
	await assert.rejects(upload(serial(0xa0, 0xa5, 0xa6, 0x5a), loader, image), /checksum/);
});

test("reject images overlapping the software stack before ignition", async () => {
	const port = serial(0xa0);
	await assert.rejects(upload(port, loader, Buffer.alloc(0xae01)), /Application size/);
	assert.deepEqual(port.packets, []);
});

for (const invert of [false, true]) {
	test(`auto ignition pulses for 500 ms with 250 ms gaps, inverted=${invert}`, async t => {
		let now = 0;
		t.mock.method(Date, "now", () => now);
		const port = serial(0xa0, 0xa5, 0xa6, 0xa5);
		const transitions: [number, boolean][] = [];
		await upload({
			...port,
			async setSignals({ dtr }) {
				transitions.push([now, Boolean(dtr)]);
			},
			async readByte(timeout) {
				if (now >= 750)
					return port.readByte();
				assert.equal(timeout, 5);
				now += timeout;
				return -1;
			},
		}, loader, image, { autoIgnitionInvertPolarity: invert });
		assert.deepEqual(transitions, [[0, invert], [0, !invert], [500, invert], [750, !invert], [750, invert]]);
	});
}

test("manual ignition leaves DTR idle during sync retries", async () => {
	const port = serial(-1, 0xa0, 0xa5, 0xa6, 0xa5);
	await upload(port, loader, image, { autoIgnition: false });
	assert.deepEqual(port.signals, [{ dtr: false, rts: false, brk: false }]);
});

test("release ignition on serial failure", async () => {
	const port = serial();
	port.write = async () => {
		throw new Error("Disconnected");
	};
	await assert.rejects(upload(port, loader, image), /Disconnected/);
	assert.deepEqual(port.signals.at(-1), { dtr: false });
});

test("require consecutive TAP results, one complete plan and a final PASS before NUL", async () => {
	const tap = "TAP version 13\r\n# suite\r\nok 1 - check\r\nok 2 - optional # SKIP absent\r\n1..2\r\n";
	const pass = "# result: PASS (0 failed)\n";
	const run = (text: string) => readTest(serial(...Buffer.from(text), 0), () => {});
	const lines: Buffer[] = [];
	const port = serial(...Buffer.from(tap + pass), 0);
	assert.equal(await readTest(port, line => lines.push(line)), 0);
	assert.equal(Buffer.concat(lines).toString(), tap + pass);
	assert.equal(await run(tap), 1);
	assert.equal(await run(tap + "# result: FAIL (1 failed)\n"), 1);
	assert.equal(await run(tap + pass + "\x04"), 1);
	for (const text of [
		tap.replace("ok 2", "ok 1"),
		tap.replace("ok 1", "ok 2"),
		tap.replace("ok 1", "not ok 1"),
		tap.replace("1..2", "1..3"),
		tap + "1..2\n",
		tap + "Bail out!\n",
	]) {
		await assert.rejects(run(text + pass), /TAP/);
	}
});
