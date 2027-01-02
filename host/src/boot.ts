import { readFile } from "node:fs/promises";
import { setTimeout as delay } from "node:timers/promises";
import { parseArgs } from "node:util";
import { AsyncSerialPort } from "@sie-js/serial";

type Port = Pick<AsyncSerialPort, "write" | "readByte" | "setSignals" | "drain">;
type LineSettings = { baudRate: number; parity: "none" | "even" | "odd" };

const PARITIES = new Map<string, LineSettings["parity"]>([["8N1", "none"], ["8E1", "even"], ["8O1", "odd"]]);
// The Mask ROM waits about 50 ms for the sync byte. It takes a second byte after its answer for the loader size.
const SYNC_INTERVAL_MS = 25;
const REPLY_TIMEOUT_MS = 3000;
const IMAGE_BYTE_TIMEOUT_MS = 0.5;
const CONSOLE_LINE: LineSettings = { baudRate: 115200, parity: "none" };
const IDLE_SIGNALS = { dtr: false, rts: false, brk: false };

const IGNITION_ON_MS = 500;
const IGNITION_OFF_MS = 250;
const HOST_COMMAND_PREFIX = "# HOST-CMD: ";
const LINE_SETTLE_MS = 5;
const EXPECT_TIMEOUT_MS = 100;
const EXPECTED_RESET_OBSERVATION_MS = 1000;
const OUTPUT_TIMEOUT_MS = 10000;
// A person presses the key on a phone.
const KEY_TIMEOUT_MS = 300000;

type TestActions = {
	restart: () => Promise<void>;
	configureLine: (settings: LineSettings) => Promise<Port>;
};

type IgnitionOptions = {
	autoIgnition?: boolean;
	autoIgnitionInvertPolarity?: boolean;
};

function frame(data: Buffer, width: 1 | 3) {
	const limit = width === 1 ? 255 : 0x1e0000;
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
			if (await port.readByte(SYNC_INTERVAL_MS) === 0xa0)
				return;
		}
	} finally {
		if (autoIgnition)
			await port.setSignals({ dtr: invert });
	}
}

async function expect(port: Port, stage: string, expected: number, timeout = REPLY_TIMEOUT_MS) {
	const byte = await port.readByte(timeout);
	if (byte < 0)
		throw new Error(`${stage} timed out`);
	if (byte !== expected)
		throw new Error(`${stage} expected 0x${expected.toString(16)}, received 0x${byte.toString(16)}`);
}

export async function upload(port: Port, loader: Buffer, app: Buffer, options: IgnitionOptions = {}) {
	const boot = frame(loader, 1);
	const image = frame(app, 3);
	await connect(port, options);
	await port.write(boot);
	await expect(port, "Mask ROM", 0xa5);
	await expect(port, "RAM initialization", 0xa7);
	await port.write(image);
	await port.drain();
	// A PTY drains at once, and an emulator takes the image at its own speed.
	await expect(port, "Application checksum", 0xa5, REPLY_TIMEOUT_MS + image.length * IMAGE_BYTE_TIMEOUT_MS);
}

function parsePositive(command: string, argument: string) {
	const value = Number(argument);
	if (!Number.isInteger(value) || value <= 0)
		throw new Error(`HOST-CMD ${command} needs a positive number`);
	return value;
}

function parseBytes(command: string, argument: string) {
	if (!/^([0-9a-f]{2})+$/i.test(argument))
		throw new Error(`HOST-CMD ${command} needs hexadecimal bytes`);
	return Buffer.from(argument, "hex");
}

async function discardLineNoise(port: Port) {
	while (await port.readByte(LINE_SETTLE_MS) >= 0)
		continue;
}

function changeLine(line: LineSettings, command: "BAUDRATE" | "FORMAT", argument: string): LineSettings {
	if (command === "BAUDRATE")
		return { ...line, baudRate: parsePositive(command, argument) };
	const parity = PARITIES.get(argument);
	if (parity === undefined)
		throw new Error("HOST-CMD FORMAT needs 8N1, 8E1 or 8O1");
	return { ...line, parity };
}

async function executeHostCommand(port: Port, command: string, argument: string) {
	switch (command) {
		case "SEND":
			await port.write(parseBytes(command, argument));
			await port.drain();
			break;
		case "EXPECT":
			for (const byte of parseBytes(command, argument)) {
				const received = await port.readByte(EXPECT_TIMEOUT_MS);
				if (received !== byte)
					throw new Error(`HOST-CMD EXPECT ${argument} received ${received}`);
			}
			break;
		case "SEND_SEQUENCE":
			await port.write(Buffer.from(Array.from({ length: parsePositive(command, argument) }, (_, index) => index)));
			await port.drain();
			break;
		case "WAIT":
			await delay(parsePositive(command, argument));
			break;
		case "DTR":
			if (argument !== "0" && argument !== "1")
				throw new Error("HOST-CMD DTR needs 0 or 1");
			await port.setSignals({ dtr: argument === "1" });
			break;
		case "PRESS":
			console.error(`>>> Press and hold the key ${argument}`);
			break;
		case "RELEASE":
			console.error(`>>> Release the key ${argument}`);
			break;
		case "BREAK":
			await port.setSignals({ brk: true });
			await delay(parsePositive(command, argument));
			await port.setSignals({ brk: false });
			break;
		default:
			throw new Error(`Unknown HOST-CMD ${command}`);
	}
}

// A phone that turns off may leave noise on the line, so only a report of the test counts.
async function hasTestContinued(port: Pick<AsyncSerialPort, "readByte">, output: (line: Buffer) => void) {
	const deadline = performance.now() + EXPECTED_RESET_OBSERVATION_MS;
	const bytes: number[] = [];
	for (let left = EXPECTED_RESET_OBSERVATION_MS; left > 0; left = deadline - performance.now()) {
		const byte = await port.readByte(left);
		if (byte >= 0)
			bytes.push(byte);
	}
	const text = Buffer.from(bytes);
	if (!text.includes("not ok") && !text.includes("Bail out!"))
		return false;
	output(text);
	return true;
}

// The test prints RESTART before it resets the chip and continues after the second upload.
export async function readTest(
	port: Port,
	output: (line: Buffer) => void,
	{ restart, configureLine }: Partial<TestActions> = {},
) {
	let line = CONSOLE_LINE;
	const bytes: number[] = [];
	let planned: number | undefined;
	let passed = 0;
	let failed = false;
	let restarted = false;
	let lastLine = "";
	let timeout = OUTPUT_TIMEOUT_MS;
	for (;;) {
		const byte = await port.readByte(timeout);
		if (byte < 0)
			throw new Error("Test output timed out");
		if (byte === 0)
			break;
		bytes.push(byte);
		if (byte !== 10)
			continue;

		const text = Buffer.from(bytes);
		bytes.length = 0;
		output(text);
		lastLine = text.toString().trim();
		timeout = OUTPUT_TIMEOUT_MS;
		if (lastLine === "# HOST-CMD: RESTART" && restart) {
			if (restarted)
				throw new Error("The test lost its state in the reset or was not reset");
			restarted = true;
			await restart();
			continue;
		}
		const reset = /^# HOST-CMD: EXPECT_RESET (\d+) (\d+) (.+)$/.exec(lastLine);
		if (reset) {
			const [, assertion, failures, name] = reset;
			if (await hasTestContinued(port, output))
				return 1;
			if (failed || failures !== "0" || Number(assertion) !== passed + 1)
				return 1;
			output(Buffer.from(`ok ${assertion} - ${name}\n1..${assertion}\n# result: PASS (0 failed)\n`));
			return 0;
		}
		if (lastLine.startsWith(HOST_COMMAND_PREFIX)) {
			for (const request of lastLine.slice(HOST_COMMAND_PREFIX.length).split("; ")) {
				const [command = "", ...words] = request.split(" ");
				const argument = words.join(" ");
				if (command === "PRESS" || command === "RELEASE")
					timeout = KEY_TIMEOUT_MS;
				if (configureLine && (command === "BAUDRATE" || command === "FORMAT")) {
					line = changeLine(line, command, argument);
					port = await configureLine(line);
					await discardLineNoise(port);
				} else {
					await executeHostCommand(port, command, argument);
				}
			}
			continue;
		}
		const plan = /^1\.\.(\d+)$/.exec(lastLine);
		const result = /^ok\s+(\d+)(?:\s|$)/.exec(lastLine);
		if (plan) {
			if (planned !== undefined)
				failed = true;
			planned = Number(plan[1]);
		} else if (result) {
			passed++;
			if (Number(result[1]) !== passed)
				failed = true;
		} else if (/^(ok\b|not ok\b|Bail out!|1\.\.|# result: FAIL)/.test(lastLine)) {
			failed = true;
		}
	}

	if (bytes.length || lastLine !== "# result: PASS (0 failed)")
		return 1;
	if (failed || passed !== planned)
		throw new Error("Failed or incomplete TAP output despite PASS");
	return 0;
}

async function main() {
	const { values, positionals } = parseArgs({
		allowPositionals: true,
		options: {
			device: { type: "string", short: "d", default: "/dev/ttyUSB0" },
			loader: { type: "string" },
			"no-ignition": { type: "boolean" },
			"invert-ignition": { type: "boolean", default: false },
			raw: { type: "boolean" },
			help: { type: "boolean", short: "h" },
		},
	});
	const [file] = positionals;
	if (values.help || !file || positionals.length !== 1) {
		console.error("Usage: boot.sh [-d DEVICE] [--no-ignition] [--invert-ignition] [--loader FILE] [--raw] APP.bin");
		return values.help ? 0 : 1;
	}

	const name = file.replace(/\.bin$/, "");
	const loader = await readFile(values.loader ?? `${name}.loader.bin`);
	const app = await readFile(file);
	let line = CONSOLE_LINE;
	let port = new AsyncSerialPort({ path: values.device, ...line, hupcl: false });
	await port.open();
	const configureLine = async (settings: LineSettings) => {
		if (settings.parity === line.parity) {
			await port.update({ baudRate: settings.baudRate });
		} else {
			await port.close();
			port = new AsyncSerialPort({ path: values.device, ...settings, hupcl: false });
			await port.open();
			await port.setSignals(IDLE_SIGNALS);
		}
		line = settings;
		return port;
	};
	try {
		const start = async (startLoader: Buffer) => {
			console.error("Waiting for E-GOLD Mask ROM...");
			await upload(port, startLoader, app, {
				autoIgnition: !values["no-ignition"],
				autoIgnitionInvertPolarity: values["invert-ignition"],
			});
		};
		await start(loader);
		if (!values.raw)
			return await readTest(
				port,
				line => process.stdout.write(line),
				{ restart: async () => start(await readFile(`${name}.restart-loader.bin`)), configureLine },
			);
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
