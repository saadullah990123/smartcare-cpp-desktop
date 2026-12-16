# SmartCare Architecture

## Overview

SmartCare uses a modular layered architecture for a native Qt 6 Widgets desktop application:

```mermaid
flowchart LR
    UI["Qt Widgets UI"]
    Services["Service / Authorization Layer"]
    Repositories["Repository Layer"]
    Models["Domain Models"]
    Database["SQLite Database"]

    UI --> Services
    UI --> Models
    Services --> Models
    Services --> Repositories
    Repositories --> Database
    Models -. "Domain data" .-> Repositories
```

## Responsibilities

- **GUI:** Qt widgets display screens and validate user input.
- **Services:** Implement application workflows and enforce role permissions.
- **Repositories:** Execute prepared SQL statements and map database rows to models.
- **Models:** Represent users, doctors, patients, appointments, and related domain objects.
- **DatabaseManager:** Opens the SQLite connection, enables foreign keys, initializes tables, and manages transactions.

The GUI must not contain SQL or bypass service authorization checks.

## Main Modules

| Module | Responsibility |
|---|---|
| `models` | Domain classes and data records |
| `services` | Authentication, booking, CRUD, and reporting workflows |
| `repositories` | Database access and data mapping |
| `database` | SQLite connection and schema initialization |
| `dsa` | Standalone algorithm and data-structure learning demonstrations |
| `gui` | Native Qt widgets and role-specific screens |
| `utils` | Validation and password hashing |
| `tests` | Automated unit and integration tests |

## Session and Authorization

Authentication produces an active `Session` containing the authenticated user's ID and role. Every service operation accepts the current session and verifies the required permission before reading or changing data.

Example authorization rules:

- Admin: all administrative operations.
- Doctor: records and appointments assigned to that doctor.
- Patient: profile, appointments, bills, and records belonging to that patient.

## Database Transactions

Booking, payment recording, and account deactivation use database transactions when multiple related operations must succeed together. Foreign keys are enabled on every SQLite connection.

