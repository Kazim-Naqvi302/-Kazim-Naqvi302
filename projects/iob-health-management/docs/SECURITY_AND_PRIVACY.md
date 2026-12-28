# Security, Privacy, and Limitations

## Data sensitivity

Health-related readings and profile details are sensitive. This demo is designed for synthetic/example values only. Never use real patient data, personal medical records, or real credentials with this application.

## Current safeguards and limitations

- Separate user and administrator menu paths.
- User-facing history is filtered by the signed-in username.
- Login allows up to three attempts per session.
- Account status can be disabled by the administrator.
- An activity log records key account and administrative actions.
- Local backup copies can be created by the administrator.

These are educational controls, not production-grade security. The app stores passwords in plain text, uses local unencrypted files, has a demonstration administrator password embedded in source, and has no database-level access control or multi-user locking.

## Before any real deployment

A real health-information system would require, at minimum:

1. Salted password hashing and secure credential management.
2. Strong authentication, role-based authorization, and session controls.
3. Encryption in transit and at rest, with managed keys.
4. Secure device identity, signed updates, and validated device communication.
5. Consent, purpose limitation, data minimization, retention, and deletion policies.
6. Tamper-resistant audit trails, secure backups, monitoring, and incident response.
7. Security testing, privacy review, accessibility testing, and applicable legal/regulatory review.
8. Clinical validation and oversight for any feature that interprets health measurements.

## Medical disclaimer

The displayed thresholds are illustrative programming examples only. They are not diagnostic thresholds or medical recommendations. Sensor readings can be inaccurate and depend on context. This program must not be used to diagnose, monitor, or treat a medical condition or to make care decisions.
