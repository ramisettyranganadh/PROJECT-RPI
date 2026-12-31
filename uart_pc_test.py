#!/usr/bin/env python3
 
import serial
import sys
 
SOF = bytes([0xAA, 0x55])
 
PING = 0x01
GET_STATUS = 0x02
GET_VERSION = 0x03
 
ACK = 0x80
NACK = 0x81
 
 
def crc16(data):
    crc = 0xFFFF
 
    for byte in data:
        crc ^= byte << 8
 
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
 
    return crc
 
 
def encode(command, payload=b""):
    if len(payload) > 256:
        raise ValueError("Payload exceeds 256 bytes")
 
    body = (
        bytes([command])
        + len(payload).to_bytes(2, "little")
        + payload
    )
 
    checksum = crc16(body)
 
    return (
        SOF
        + body
        + checksum.to_bytes(2, "little")
    )
 
 
def receive_frame(port):
    header = port.read(5)
 
    if len(header) != 5:
        raise TimeoutError("Incomplete response header")
 
    if header[:2] != SOF:
        raise ValueError("Invalid response SOF")
 
    command = header[2]
    length = int.from_bytes(header[3:5], "little")
 
    if length > 256:
        raise ValueError("Invalid payload length")
 
    remaining = port.read(length + 2)
 
    if len(remaining) != length + 2:
        raise TimeoutError("Incomplete response payload")
 
    payload = remaining[:length]
    received_crc = int.from_bytes(
        remaining[length:],
        "little"
    )
 
    calculated_crc = crc16(
        header[2:] + payload
    )
 
    if received_crc != calculated_crc:
        raise ValueError("Response CRC mismatch")
 
    return command, payload
 
 
def test_command(port, command, name):
    print(f"\n[TEST] {name}")
 
    request = encode(command)
 
    port.reset_input_buffer()
    port.write(request)
    port.flush()
 
    try:
        response_command, payload = receive_frame(port)
 
        if response_command != ACK:
            print(f"[FAIL] Unexpected response: 0x{response_command:02X}")
            return False
 
        if not payload or payload[0] != command:
            print("[FAIL] Response command mismatch")
            return False
 
        print(f"[PASS] {name}")
        print(f"[RX] Payload: {payload.hex(' ')}")
 
        return True
 
    except (TimeoutError, ValueError) as error:
        print(f"[FAIL] {error}")
        return False
 
 
def main():
    device = sys.argv[1] if len(sys.argv) > 1 else "/dev/ttyUSB0"
 
    with serial.Serial(
        device,
        baudrate=115200,
        bytesize=serial.EIGHTBITS,
        parity=serial.PARITY_NONE,
        stopbits=serial.STOPBITS_ONE,
        timeout=3
    ) as port:
 
        results = [
            test_command(port, PING, "PING"),
            test_command(port, GET_STATUS, "GET_STATUS"),
            test_command(port, GET_VERSION, "GET_VERSION"),
        ]
 
    print("\n========== TEST SUMMARY ==========")
    print(f"Passed: {sum(results)}")
    print(f"Failed: {len(results) - sum(results)}")
 
    return 0 if all(results) else 1
 
 
if __name__ == "__main__":
    sys.exit(main())
