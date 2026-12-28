# Internet of Bodies (IoB) Monitor

A professional C++17 console project that demonstrates how an Internet of Bodies (IoB) platform can collect, review, store and summarize body-related sensor readings.

![IoB project cover](assets/iob-cover.svg)

![IoB workflow](assets/iob-workflow.svg)

## Project overview

The Internet of Bodies is an ecosystem of connected devices that collect or interact with data from the human body. Examples include smartwatches, fitness bands and connected medical devices. This project models a small educational monitoring dashboard.

## Features

- Admin login with a three-attempt limit
- Dashboard summary and latest-reading view
- Manual sensor-reading entry
- Simulated wearable sensor data generation
- Heart rate, temperature, oxygen saturation and step-count fields
- Demonstration-only status flagging
- Reading history
- Persistent local CSV-style storage
- Exportable text summary report
- Privacy and security guidance
- Input validation and malformed-record handling

## Technology

- C++17
- Standard C++ library only
- Local text files for persistence

## Build and run

### Windows (MinGW / g++)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Internet_of_Bodies_Monitor.cpp -o iob_monitor.exe
iob_monitor.exe
```

### Linux / macOS
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Internet_of_Bodies_Monitor.cpp -o iob_monitor
./iob_monitor
```

## Demo login

- Username: `admin`
- Password: `IoB@2026`

Change these demonstration credentials before any private demonstration. They are hard-coded for a beginner-friendly classroom project and are not secure production authentication.

## Data files

The program creates these files in its current working directory:

- `iob_readings.csv` — saved sensor readings
- `iob_summary_report.txt` — exported report

Back up these files before deleting or moving them. They contain whatever values are entered during the demonstration.

## Important safety and privacy notice

This is an academic software simulation. It does not connect to real sensors, Bluetooth devices, cloud services or medical equipment. Generated values are fictional, and the simple status thresholds are demonstration rules only—not clinical reference ranges, diagnosis or treatment advice. Never use this program to make health decisions.

A real IoB deployment would require validated devices, secure communication, encryption, strong authentication, access controls, informed consent, retention policies, security testing and appropriate clinical/regulatory review.

## Project structure

```text
internet-of-bodies/
├── Internet_of_Bodies_Monitor.cpp
├── README.md
├── .gitignore
├── assets/
│   ├── iob-cover.svg
│   └── iob-workflow.svg
└── docs/
    ├── ARCHITECTURE.md
    └── TESTING.md
```

## References

- [RAND — The Internet of Bodies: Opportunities, Risks, and Governance](https://www.rand.org/pubs/research_reports/RR3226.html)
- [Cloud Security Alliance — Leveraging the Health Data from IoT Wearables](https://cloudsecurityalliance.org/artifacts/leveraging-the-health-data-from-iot-wearables)
- [IAPP — The digital body: Rethinking privacy and security in wearable health trackers](https://www.iapp.org/news/a/the-digital-body-rethinking-privacy-and-security-in-wearable-health-trackers)

---
Created as an educational portfolio project by Kazim Naqvi.
