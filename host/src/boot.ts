import { readFile } from "node:fs/promises";
import { parseArgs } from "node:util";
import { AsyncSerialPort } from "@sie-js/serial";

type Port = Pick<AsyncSerialPort, "write" | "readByte" | "setSignals" | "drain">;

const IGNITION_ON_MS = 500;
const IGNITION_OFF_MS = 250;

type IgnitionOptions = {
	autoIgnition?: boolean;
	autoIgnitionInvertPolarity?: boolean;
};

function frame(data: Buffer, width: 1 | 2) {
	const limit = width === 1 ? 255 : 0xae00;
	if (!data.length || data.length > limit)
		throw new Error(`${width === 1 ? "Loader" : "Application"} size must be 1..${limit} bytes`);

	const packet = Buffer.alloc(width + data.length + 1);
	packet.writeUIntLE(data.length, 0, width);
	data.copy(packet, width);
	packet[packet.length - 1] = data.reduce((xor, byte) => xor ^ byte, 0);
	return packet;
}

async function connect(port: Port, options: IgnitionOptions) {
	const { autoIgnition = true, autoIgnitionInvertPolarity: invert = false } = options;
	await port.setSignals({ dtr: invert, rts: false, brk: false });
	const deadline = Date.now() + 30000;
	let ignition = false;
	let nextToggle = 0;
	try {
		for (;;) {
			const now = Date.now();
			if (now >= deadline)
				throw new Error("Timeout waiting for Mask ROM A0");
			if (autoIgnition && now >= nextToggle) {
				ignition = !ignition;
				await port.setSignals({ dtr: ignition !== invert });
				nextToggle = now + (ignition ? IGNITION_ON_MS : IGNITION_OFF_MS);
			}
			await port.write(Buffer.from([0x55]));
			if (await port.readByte(5) === 0xa0)
				return;
		}
	} finally {
		if (autoIgnition)
			await port.setSignals({ dtr: invert });
	}
}

async function expect(port: Port, stage: string, expected: number) {
	const byte = await port.readByte(3000);
	if (byte < 0)
		throw new Error(`${stage} timed out`);
	if (byte !== expected)
		throw new Error(`${stage} expected 0x${expected.toString(16)}, received 0x${byte.toString(16)}`);
}

export async function upload(port: Port, loader: Buffer, app: Buffer, options: IgnitionOptions = {}) {
	const boot = frame(loader, 1);
	const image = frame(app, 2);
	await connect(port, options);
	await port.write(boot);
	await expect(port, "Mask ROM", 0xa5);
	await expect(port, "RAM initialization", 0xa6);
	await port.write(image);
	await port.drain();
	await expect(port, "Application checksum", 0xa5);
}

export async function readTest(port: Pick<AsyncSerialPort, "readByte">, output: (line: Buffer) => void) {
	const bytes: number[] = [];
	let planned: number | undefined;
	let passed = 0;
	let failed = false;
	for (;;) {
		const byte = await port.readByte(10000);
		if (byte < 0)
			throw new Error("Test output timed out");
		if (byte === 4 && !bytes.length)
			break;
		if (byte !== 4) {
			bytes.push(byte);
			if (byte !== 10)
				continue;
		}

		const line = Buffer.from(bytes);
		bytes.length = 0;
		output(line);
		const text = line.toString().trim();
		const plan = /^1\.\.(\d+)(?:\s*#.*)?$/.exec(text);
		if (plan) {
			if (planned !== undefined)
				failed = true;
			planned = Number(plan[1]);
		} else if (/^ok\b/.test(text)) {
			passed++;
		} else if (/^(not ok\b|Bail out!)/.test(text)) {
			failed = true;
		}
		if (byte === 4)
			break;
	}
	const status = await port.readByte(1000);
	if (status !== 0 && status !== 1)
		throw new Error("Missing or invalid test status");
	if (!status && (failed || passed !== planned))
		throw new Error("Failed or incomplete TAP output despite successful exit status");
	return status;
}

async function main() {
	const { values, positionals } = parseArgs({
		allowPositionals: true,
		options: {
			device: { type: "string", short: "d", default: "/dev/ttyUSB0" },
			loader: { type: "string" },
			"no-ignition": { type: "boolean" },
			"invert-ignition": { type: "boolean", default: false },
			test: { type: "boolean" },
			help: { type: "boolean", short: "h" },
		},
	});
	const [file] = positionals;
	if (values.help || !file || positionals.length !== 1) {
		console.error("Usage: boot.sh [-d DEVICE] [--no-ignition] [--invert-ignition] [--loader FILE] [--test] APP.bin");
		return values.help ? 0 : 1;
	}

	const loader = await readFile(values.loader ?? new URL("../../build/loaders/ramloader.bin", import.meta.url));
	const app = await readFile(file);
	const port = new AsyncSerialPort({ path: values.device, baudRate: 115200, hupcl: false });
	await port.open();
	try {
		console.error("Waiting for E-GOLD Mask ROM...");
		await upload(port, loader, app, {
			autoIgnition: !values["no-ignition"],
			autoIgnitionInvertPolarity: values["invert-ignition"],
		});
		if (values.test)
			return await readTest(port, line => process.stdout.write(line));
		for (;;) {
			const chunk = await port.readNextChunk();
			if (!chunk)
				return 0;
			process.stdout.write(chunk);
		}
	} finally {
		await port.close();
	}
}

if (import.meta.main) {
	main().then(code => {
		process.exitCode = code;
	}).catch(error => {
		console.error(error.message);
		process.exitCode = 1;
	});
}
