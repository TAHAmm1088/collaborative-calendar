# Collaborative Calendar

Schedule tasks and recurring events on a Persian calendar. Invite other users to a meeting, accept or decline invitations and inspect date-range reports.

## Build and run

Use a C++20 compiler and GNU Make on Linux. Run these commands from the project root.

```sh
make
./calendar < tests/meeting.in
```

This command-line edition covers phases 1 and 2. Run ./calendar to enter commands from the example files. An optional holiday CSV uses a header followed by day,month,year rows. Accounts and events last for one run. Use fictional demo credentials only. The tests cover a daily schedule, task reporting, meeting acceptance, rejection and time conflicts.

## Checks

Run `make test` with Python 3 installed. Use `make clean` to remove the binary.

Advanced Programming coursework · University of Tehran
