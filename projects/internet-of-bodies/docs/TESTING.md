# Build and smoke-test checklist

## Compile

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Internet_of_Bodies_Monitor.cpp -o iob_monitor
```

## Manual smoke tests

1. Start the program and log in with the demo credentials in the README.
2. Enter an incorrect password three times; access should be denied.
3. Log in and open the dashboard with no readings; it should show an empty-state message.
4. Generate a simulated reading; the program should save and display it.
5. Exit and restart; the reading should still appear in history.
6. Enter a manual reading using valid values.
7. Try invalid menu input and out-of-range sensor values; the program should ask again.
8. Export the summary and verify `iob_summary_report.txt` is created.
9. Log out and verify the application returns to the login/exit flow.

## Safety check

Confirm that the interface and report clearly state that readings are simulated or manually entered and that this project is not a medical device.
