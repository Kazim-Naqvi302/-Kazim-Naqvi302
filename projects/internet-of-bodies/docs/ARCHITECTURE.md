# Architecture

## Data flow

1. **Input layer:** Admin enters a reading or asks the simulator to generate fictional wearable values.
2. **Validation layer:** Numeric input is checked against broad software input bounds to reject malformed entries.
3. **Evaluation layer:** A clearly labelled demonstration rule classifies a reading as `REVIEW` or `WITHIN DEMO LIMITS`.
4. **Persistence layer:** Readings are stored in `iob_readings.csv` in the current working directory.
5. **Presentation layer:** Dashboard, latest reading, history and text export display the saved information.

## Main data model

`Reading` contains a timestamp, heart rate, temperature, oxygen saturation, step count and a short note.

## Trust boundaries and limitations

- This prototype has no real sensor, Bluetooth, network, cloud or medical-device integration.
- The default admin credentials are hard-coded for demonstration only.
- Local text-file storage is not encrypted and must not be used for sensitive real health data.
- Status thresholds are not medical reference ranges and must not be used for diagnosis.
- Production systems need security engineering, consent management, device validation, clinical oversight and applicable legal review.
