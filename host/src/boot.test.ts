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
const image = Buffer.alloc(0x102);
image[0x101] = 0x42;

test("retry sync, send LEN8 and LEN24 frames, preserve immediate test output", async () => {
	const port = serial(-1, 0xa0, 0xa5, 0xa7, 0xa5, 0x41, 0x0a, 0);
	await upload(port, loader, image);
	assert.deepEqual(port.packets, ["55", "55", "04a55aa5a5ff", "020100" + "00".repeat(257) + "4242"]);
	const output: Buffer[] = [];
	assert.equal(await readTest(port, line => output.push(line)), 1);
	assert.deepEqual(output, [Buffer.from("A\n")]);
});

test("stop before LEN24 on RAM failure or a legacy LEN16 loader", async () => {
	for (const reply of [0x5a, 0xa6]) {
		const port = serial(0xa0, 0xa5, reply);
		await assert.rejects(upload(port, loader, image), /RAM initialization/);
		assert.equal(port.packets.length, 2);
	}
});

test("reject truncated test result and corrupted application", async () => {
	await assert.rejects(readTest(serial(...Buffer.from("1..1\n")), () => {}), /timed out/);
	await assert.rejects(upload(serial(0xa0, 0xa5, 0xa7, 0x5a), loader, image), /checksum/);
});

test("encode the full 30-segment application length", async () => {
	const port = serial(0xa0, 0xa5, 0xa7, 0xa5);
	await upload(port, loader, Buffer.alloc(0x1e0000));
	assert.equal(port.packets[2]?.slice(0, 6), "00001e");
});

test("reject empty or oversized applications before ignition", async () => {
	const port = serial(0xa0);
	await assert.rejects(upload(port, loader, Buffer.alloc(0)), /Application size/);
	await assert.rejects(upload(port, loader, Buffer.alloc(0x1e0001)), /Application size/);
	assert.deepEqual(port.signals, []);
	assert.deepEqual(port.packets, []);
});

for (const invert of [false, true]) {
	test(`auto ignition pulses for 500 ms with 250 ms gaps, inverted=${invert}`, async t => {
		let now = 0;
		t.mock.method(Date, "now", () => now);
		const port = serial(0xa0, 0xa5, 0xa7, 0xa5);
		const transitions: [number, boolean][] = [];
		await upload({
			...port,
			async setSignals({ dtr }) {
				transitions.push([now, Boolean(dtr)]);
			},
			async readByte(timeout) {
				if (now >= 750)
					return port.readByte();
				assert.equal(timeout, 25);
				now += timeout;
				return -1;
			},
		}, loader, image, { autoIgnitionInvertPolarity: invert });
		assert.deepEqual(transitions, [[0, invert], [0, !invert], [500, invert], [750, !invert], [750, invert]]);
	});
}

test("manual ignition leaves DTR idle during sync retries", async () => {
	const port = serial(-1, 0xa0, 0xa5, 0xa7, 0xa5);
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

test("upload once more after RESTART and continue the numbering", async () => {
	const first = "TAP version 13\nok 1 - before\n# HOST-CMD: RESTART\n";
	const second = "TAP version 13\nok 2 - after\n1..2\n# result: PASS (0 failed)\n";
	let restarts = 0;
	const restart = async () => {
		restarts++;
	};
	assert.equal(await readTest(serial(...Buffer.from(first + second), 0), () => {}, { restart }), 0);
	assert.equal(restarts, 1);
	await assert.rejects(readTest(serial(...Buffer.from(first + first)), () => {}, { restart }), /lost its state/);
	assert.equal(restarts, 2);
});

test("pass an expected reset only when the test does not continue", async () => {
	const start = "TAP version 13\nok 1 - before\n";
	const lines: string[] = [];
	const collect = (line: Buffer) => lines.push(line.toString());
	assert.equal(await readTest(serial(...Buffer.from(start + "# HOST-CMD: EXPECT_RESET 2 0 reset works\n"), 0), collect), 0);
	assert.equal(lines.at(-1), "ok 2 - reset works\n1..2\n# result: PASS (0 failed)\n");
	const continued = "# HOST-CMD: EXPECT_RESET 2 0 reset works\nnot ok 2 - the code continues\n";
	assert.equal(await readTest(serial(...Buffer.from(start + continued)), collect), 1);
	assert.match(lines.at(-1) ?? "", /not ok 2/);
	assert.equal(await readTest(serial(...Buffer.from(start + "# HOST-CMD: EXPECT_RESET 2 1 reset works\n")), collect), 1);
});

test("execute host commands in order and reject unknown ones", async () => {
	const commands = "# HOST-CMD: WAIT 1\n# HOST-CMD: SEND 0041ff\n# HOST-CMD: BREAK 1\n# HOST-CMD: SEND_SEQUENCE 257\n";
	const port = serial(...Buffer.from(commands + "ok 1 - received\n1..1\n# result: PASS (0 failed)\n"), 0);
	assert.equal(await readTest(port, () => {}), 0);
	const sequence = Buffer.from(Array.from({ length: 257 }, (_, index) => index));
	assert.deepEqual(port.packets, ["0041ff", sequence.toString("hex")]);
	assert.deepEqual(port.signals, [{ brk: true }, { brk: false }]);
	await assert.rejects(readTest(serial(...Buffer.from("# HOST-CMD: JUMP\n")), () => {}), /Unknown HOST-CMD JUMP/);
	await assert.rejects(readTest(serial(...Buffer.from("# HOST-CMD: WAIT x\n")), () => {}), /positive number/);
	await assert.rejects(readTest(serial(...Buffer.from("# HOST-CMD: SEND 0z\n")), () => {}), /hexadecimal bytes/);
	await assert.rejects(readTest(serial(...Buffer.from("# HOST-CMD: SEND 41 42\n")), () => {}), /hexadecimal bytes/);
});

test("change the line settings on the port that sends the next bytes", async () => {
	const command = "# HOST-CMD: FORMAT 8E1; BAUDRATE 9600; SEND 6174; EXPECT 6174; BAUDRATE 115200; FORMAT 8N1\n";
	const console = serial(...Buffer.from(command), -1);
	const line = serial(0, -1, -1, 0x61, 0x74, -1, -1, ...Buffer.from("ok 1 - echo\n1..1\n# result: PASS (0 failed)\n"), 0);
	const settings: unknown[] = [];
	const configureLine = async (value: unknown) => {
		settings.push(value);
		return line;
	};
	assert.equal(await readTest(console, () => {}, { configureLine }), 0);
	assert.deepEqual(console.packets, []);
	assert.deepEqual(line.packets, ["6174"]);
	assert.deepEqual(settings, [
		{ baudRate: 115200, parity: "even" },
		{ baudRate: 9600, parity: "even" },
		{ baudRate: 115200, parity: "even" },
		{ baudRate: 115200, parity: "none" },
	]);
	const wrongEcho = serial(...Buffer.from("# HOST-CMD: EXPECT 6174\n"), 0x61, 0x54);
	await assert.rejects(readTest(wrongEcho, () => {}), /EXPECT 6174 received 84/);
	const wrongFormat = serial(...Buffer.from("# HOST-CMD: FORMAT 7E1\n"));
	await assert.rejects(readTest(wrongFormat, () => {}, { configureLine }), /FORMAT needs/);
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
