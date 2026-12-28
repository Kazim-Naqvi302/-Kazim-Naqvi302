# Internet of Bodies (IoB) — Advanced Smart Health Management System

A C++17 console-based educational simulation that demonstrates how an Internet of Bodies (IoB) platform could organize user accounts, simulated health readings, connected-device records, simple threshold alerts, and administrative reporting.

![IoB project cover](../../assets/iob-project-cover.svg)

![IoB system architecture](../../assets/iob-system-architecture.svg)

## Project at a glance

| Area | Implementation |
|---|---|
| Language | C++17 |
| Interface | Menu-driven console application |
| Storage | Local plain-text files |
| Analytics | Transparent, rule-based demonstration checks |
| Export | CSV health-record report |
| Access | Separate user and administrator menus |

## Features

### User portal
- New user registration and login with a three-attempt limit.
- Profile editing and password change.
- Add simulated readings for heart rate, blood glucose, oxygen saturation, temperature, blood pressure, and daily steps.
- View personal reading history and latest summary.
- Register wearable, implantable, and ingestible device records.
- View registered devices and educational IoB explanations.
- Logout and activity logging.

### Administrator portal
- Admin login with a three-attempt limit.
- View registered users and enable/disable accounts.
- View all records or search by username.
- Review registered devices and enable/disable device records.
- View system statistics and record counts.
- Export readings to CSV.
- Review the activity/audit log.
- Create local backup copies of data files.
- View IoB concepts, benefits, risks, evolution, and references.

## Technology and concepts demonstrated

- C++ structures, functions, vectors, loops, conditionals, and input validation.
- File handling using `ifstream` and `ofstream`.
- Date/time handling and unique record identifiers.
- Menu-driven program design and role-separated workflows.
- Basic data summaries, CSV generation, and local backup.
- Transparent threshold-based notices for demonstration values.

## Build and run

Requirements: a C++ compiler with C++17 support.

### Linux / macOS
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 IoB_Advanced_Health_Management_System.cpp -o iob_system
./iob_system
```

### Windows (MinGW)
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 IoB_Advanced_Health_Management_System.cpp -o iob_system.exe
iob_system.exe
```

## Demonstration administrator account

- Username: `admin`
- Password: `admin123`

Change these demonstration credentials in the source before any private demonstration. The current version stores user passwords as plain text in a local file. This is intentionally documented as a learning prototype and is **not secure for production**.

## Local files created at runtime

| File | Purpose |
|---|---|
| `iob_users.txt` | Registered user profiles and demo passwords |
| `iob_health_records.txt` | Simulated readings |
| `iob_devices.txt` | Registered device metadata |
| `iob_activity_log.txt` | Login and system activity |
| `iob_health_report.csv` | Admin-exported CSV report |
| `backup_iob_*.txt` | Local backup copies |

These runtime files are excluded from version control. Do not commit real health information, credentials, or patient records.

## Test

A repeatable smoke test is provided:

```bash
bash tests/smoke_test.sh
```

GitHub Actions also compiles the program and runs the smoke test on pushes and pull requests.

## Important safety, privacy, and scope notes

- This is an **educational simulation**, not a medical device or clinical decision-support system.
- It does not connect to real sensors, implants, ingestible devices, Bluetooth, the internet, a cloud platform, or a hospital system.
- The program does not contain a trained AI model. Its notices are simple, visible threshold rules for demonstrating data processing.
- The sample thresholds are not medical advice, diagnostic criteria, or treatment guidance. Real readings depend on context, age, device accuracy, and clinical assessment.
- Do not enter real patient data or other sensitive health information.
- Local text files do not provide encryption, secure password hashing, database transactions, multi-user concurrency, or production-grade access control.

See [Architecture](docs/ARCHITECTURE.md) and [Security & Privacy](docs/SECURITY_AND_PRIVACY.md) for more detail.

## Future improvements

- SQLite database with migrations and data validation.
- Password hashing, salted credentials, and stronger role-based access control.
- Encrypted storage, secure backups, and retention controls.
- A separate web/mobile dashboard with authenticated APIs.
- Device integration using documented vendor protocols and consent.
- Properly validated analytics reviewed by qualified healthcare professionals.
- Automated tests for account, record, and export workflows.

## References

- RAND, *The Internet of Bodies: Opportunities, Risks, and Governance*: https://www.rand.org/pubs/research_reports/RR3226.html
- OECD, Digital Health: https://www.oecd.org/en/topics/policy-issues/digital-health.html
- World Health Organization, Digital Health: https://www.who.int/health-topics/digital-health
- U.S. FDA, Digital Health Center of Excellence: https://www.fda.gov/medical-devices/digital-health-center-excellence

---

*Built as an academic C++ / AICT portfolio project. The software demonstrates core programming and record-management concepts; it is not intended for real patient care.*
