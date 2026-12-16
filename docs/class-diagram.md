# SmartCare Core Class Diagram

## Diagram

```mermaid
classDiagram
    class User {
        <<abstract>>
        -id: int
        -name: QString
        -email: QString
        -passwordHash: QString
        -role: UserRole
        -isActive: bool
        +login()
        +logout()
        +updateProfile()
        +validateCredentials()
    }

    class Admin
    class Doctor {
        -specialization: QString
        -departmentId: int
        -consultationFee: double
        -availability: QString
        +viewAppointments()
        +updateAppointmentStatus()
        +updateAvailability()
    }

    class Patient {
        -phone: QString
        -address: QString
        -dateOfBirth: QDate
        +searchDoctors()
        +bookAppointment()
        +cancelAppointment()
        +viewAppointmentHistory()
    }

    class Department
    class Appointment {
        -status: AppointmentStatus
        -tokenNumber: int
        +validate()
        +book()
        +cancel()
        +reschedule()
    }

    class Schedule
    class MedicalRecord
    class Billing
    class QueueManager

    class AuthService
    class AppointmentService
    class DoctorService
    class PatientService
    class ReportService
    class DatabaseManager

    class UserRepository
    class DoctorRepository
    class PatientRepository
    class AppointmentRepository
    class DepartmentRepository
    class BillingRepository
    class MedicalRecordRepository

    User <|-- Admin
    User <|-- Doctor
    User <|-- Patient
    Doctor --> Department
    Appointment --> Patient
    Appointment --> Doctor
    Appointment --> Department
    Schedule --> Doctor
    MedicalRecord --> Patient
    MedicalRecord --> Doctor
    Billing --> Appointment
    QueueManager --> Appointment

    AuthService --> UserRepository
    AppointmentService --> AppointmentRepository
    DoctorService --> DoctorRepository
    PatientService --> PatientRepository
    ReportService --> AppointmentRepository
    ReportService --> BillingRepository

    UserRepository --> DatabaseManager
    DoctorRepository --> DatabaseManager
    PatientRepository --> DatabaseManager
    AppointmentRepository --> DatabaseManager
    DepartmentRepository --> DatabaseManager
    BillingRepository --> DatabaseManager
    MedicalRecordRepository --> DatabaseManager
```

## Core Class Responsibilities

### User

The base class for authenticated people. It stores identity and account state, while derived classes add role-specific data. A virtual interface allows role-sensitive behavior without placing authorization rules in widgets.

### Admin

Represents the administrative role and coordinates high-level account, doctor, patient, department, appointment, queue, billing, and report operations through services.

### Doctor

Stores specialization and clinical scheduling information. It provides doctor-facing appointment and availability operations, while medical record and appointment repositories enforce record ownership and authorization.

### Patient

Stores non-sensitive educational profile information and provides patient-facing search and appointment actions. The patient can only access records, appointments, and bills linked to the current patient account.

### Appointment

Represents one requested or scheduled visit. Its status is an enum and prevents free-text status values. Validation and repository constraints prevent a doctor from receiving conflicting active appointments.

### Schedule

Defines a doctor's working period. Availability generation converts it into individual slots using `slotDuration`.

### QueueManager

Uses a FIFO queue for ordinary patient waiting. Emergency triage is represented separately and is never based on payment or arbitrary user choices.

### MedicalRecord

Stores a visit note with patient and doctor ownership. Access is limited through service authorization checks and repository queries.

### Billing

Links one appointment to an invoice amount and payment status. Payment activity is stored separately so a bill can have auditable payment history.

