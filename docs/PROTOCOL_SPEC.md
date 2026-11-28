# BILLI local message protocol v1

All eight managers run as software components in one ESP32 application. They are not eight ESP32 devices and do not need network connectivity. The first transport is an in-process router; an ESP-IDF adapter may bridge this interface to bounded FreeRTOS queues.

## Envelope
The fixed header carries protocol major/minor, message and correlation IDs, source/destination manager IDs, type, priority, monotonic timestamp, timeout and payload length. Payload is bounded to 192 bytes. Version 1 deliberately uses a fixed-size envelope to avoid heap allocation in the hot path.

## Safety
Emergency-priority commands are not ordinary manager commands. Guardian owns safety decisions; actuator managers must independently reject stale, malformed, out-of-range or non-authorized motion requests. A software veto is not a physical emergency stop.

## Offline compatibility
No cloud service, DNS, Wi-Fi or remote inference is required. Any persistent transport or serialization format must be explicitly versioned and tested. Do not serialize C++ object memory directly across versions; define byte order and field encoding before adding wire transport.
