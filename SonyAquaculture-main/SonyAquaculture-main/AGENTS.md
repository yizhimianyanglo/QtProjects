# Repository Guidelines

## Project Structure

This repository is a Qt Widgets aquaculture monitoring application. C++ sources,
headers, and Designer forms live at the project root. `res.qrc` and `ptr/` hold
application resources; `include/` and `lib/` provide the bundled slide-button
library. `build/` and `exe/` contain generated output and should not be edited.

The Modbus RTU data path is implemented by `modbusmanger.*`,
`modbusrequestqueue.*`, and `monitor_types.h`. `ModbusManager` owns the
`QModbusRtuSerialMaster` in its worker `QThread`; GUI code communicates through
signals, slots, and value-based `MonitorSnapshot` objects. The request queue
keeps reads FIFO, prepends control writes, and deduplicates pending requests.
`realtimegraphdata.*` consumes the latest valid snapshots for the trend view.

`modbus.ini` is the runtime point table and serial configuration. Addresses are
Modbus PDU zero-based. Keep field names and control names synchronized with the
configured `[Points/*]` and `[Controls/*]` sections.

## Build

Use a Qt 5.15 MinGW kit. The application qmake project enables `core`, `gui`,
`widgets`, `charts`, `sql`, `serialbus`, and `serialport`:

```sh
qmake Sony-Aquaculture.pro
mingw32-make
```

Run `exe/Sony-Aquaculture.exe` from the project directory so resources and Qt
runtime libraries resolve correctly. Prefer a separate build directory and do
not commit generated binaries, Makefiles, or Qt Creator user files.

## Modbus Development

Keep serial access, timers, and request processing in the Modbus worker thread;
do not call `QModbusRtuSerialMaster` directly from a widget. Qt's built-in
retry count is disabled; request-level timeout and retry behavior belongs to
`ModbusManager`. Writes are high priority and are not automatically reissued
after a disconnect. Failed reads preserve the last value and mark its quality
`Stale`; `Bad` values must not participate in alarms or persistence.

Change field point-table values in `modbus.ini` when possible instead of hard-coding
addresses, data types, byte order, or divisors in C++. Keep comments concise and
follow the existing four-space indentation, same-line braces, Qt signal/slot
style, PascalCase class names, and lower-case method/variable names.

## Tests

The Modbus unit tests are in `tests/`. Build them outside the source tree:

```sh
mkdir ../modbus-tests-build
cd ../modbus-tests-build
qmake ../SonyAquaculture-main/tests/modbus_tests.pro
mingw32-make
release/modbus_tests.exe -o test-results.txt,txt
```

The suite covers register decoding, queue ordering and deduplication, retries,
device-state thresholds, reconnect backoff, and stale snapshot handling. For
manual verification, use a Modbus Slave simulator with virtual COM ports and
`9600/8E1`, then confirm 13-point polling, write feedback, reconnection, and
sub-200 ms healthy-response UI refresh.

## Changes and Reviews

Keep changes focused and preserve existing user modifications. Include the
affected modules, Qt kit, test commands, and any required serial or database
setup in reviews. The old TCP data source and database state thread remain in
the checkout for reference but are not part of `Sony-Aquaculture.pro`.
