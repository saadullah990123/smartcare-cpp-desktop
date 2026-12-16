# SmartCare Database ER Diagram

## Diagram

```mermaid
erDiagram
    USERS ||--o| DOCTORS : "can be"
    USERS ||--o| PATIENTS : "can be"
    DEPARTMENTS ||--o{ DOCTORS : contains
    DEPARTMENTS ||--o{ APPOINTMENTS : categorizes
    DOCTORS ||--o{ SCHEDULES : owns
    DOCTORS ||--o{ APPOINTMENTS : receives
    PATIENTS ||--o{ APPOINTMENTS : books
    APPOINTMENTS ||--o| MEDICAL_RECORDS : produces
    APPOINTMENTS ||--o| BILLS : generates
    BILLS ||--o{ PAYMENTS : receives

    USERS {
        INTEGER id PK
        TEXT name
        TEXT email UK
        TEXT password_hash
        TEXT role
        INTEGER is_active
        TEXT created_at
        TEXT updated_at
    }

    DEPARTMENTS {
        INTEGER id PK
        TEXT name UK
        TEXT description
        INTEGER is_active
    }

    DOCTORS {
        INTEGER id PK
        INTEGER user_id FK
        INTEGER department_id FK
        TEXT specialization
        REAL consultation_fee
        INTEGER is_active
    }

    PATIENTS {
        INTEGER id PK
        INTEGER user_id FK
        TEXT phone
        TEXT address
        TEXT date_of_birth
        TEXT gender
    }

    SCHEDULES {
        INTEGER id PK
        INTEGER doctor_id FK
        TEXT date
        TEXT start_time
        TEXT end_time
        INTEGER slot_duration_minutes
        INTEGER is_active
    }

    APPOINTMENTS {
        INTEGER id PK
        INTEGER patient_id FK
        INTEGER doctor_id FK
        INTEGER department_id FK
        TEXT appointment_date
        TEXT appointment_time
        TEXT status
        INTEGER token_number
        INTEGER queue_status
        TEXT created_at
        TEXT updated_at
        UNIQUE doctor_id appointment_date appointment_time status
    }

    MEDICAL_RECORDS {
        INTEGER id PK
        INTEGER patient_id FK
        INTEGER doctor_id FK
        INTEGER appointment_id FK
        TEXT visit_date
        TEXT notes
        TEXT created_at
        TEXT updated_at
    }

    BILLS {
        INTEGER id PK
        INTEGER appointment_id FK
        REAL total_amount
        TEXT payment_status
        TEXT created_at
        TEXT updated_at
    }

    PAYMENTS {
        INTEGER id PK
        INTEGER bill_id FK
        REAL amount
        TEXT payment_method
        TEXT payment_date
        TEXT reference
    }
```

## Integrity Rules

- SQLite foreign-key enforcement is enabled for each connection.
- Doctors and patients reference accounts in `users`, but appointments and medical history are retained if a user is deactivated.
- Deleting a doctor or patient should use account deactivation rather than hard deletion.
- A doctor cannot have two active appointments in the same date and time slot.
- Appointments use `Pending`, `Confirmed`, `Cancelled`, `Completed`, or `NoShow`.
- Bills use a unique appointment relationship.
- Payment amounts and invoice totals are stored as decimal-safe application values and validated before database writes.
