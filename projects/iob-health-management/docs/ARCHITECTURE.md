# System Architecture

This project models an educational IoB data flow. Every stage below is simulated or represented by local console/file operations; no real sensor or remote service is connected.

## Conceptual flow

```mermaid
flowchart LR
    A[Human body] --> B[Wearable / implantable / ingestible sensor]
    B --> C[Connectivity: Bluetooth / Wi-Fi]
    C --> D[Phone or gateway]
    D --> E[Data processing]
    E --> F[Rule-based demo checks]
    F --> G[User console]
    F --> H[Admin reports]
    E --> I[Local text-file storage]
```

## Implemented modules

1. **Account module** — registration, user login, admin login, profile editing, password change, and account status.
2. **Health record module** — captures user-entered example readings and stores them with a record ID and timestamp.
3. **Device registry** — stores a device name, category, model, status, owner, and registration time.
4. **Rule checker** — compares entered values with simple demonstration thresholds and prints notices. It is not a diagnostic algorithm.
5. **Admin reporting** — aggregates record counts, searches records, exports CSV, reviews activity, and creates local backups.
6. **Educational module** — explains IoB, components, device categories, benefits, risks, evolution, and references.

## Data files

- `iob_users.txt`
- `iob_health_records.txt`
- `iob_devices.txt`
- `iob_activity_log.txt`

The application reads and writes these files in its current working directory. Keep them private and out of source control.
