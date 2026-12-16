# Phase 1 Requirements and Technical Decisions

## Confirmed Requirements

- Native Windows desktop application
- C++17
- Qt 6 Widgets
- SQLite with Qt SQL
- CMake
- Role-separated Admin, Doctor, and Patient workflows
- Server-side role and ownership authorization
- Prepared SQL statements and foreign-key enforcement
- Soft deletion for doctor and patient records that have history
- Separate FIFO queue and emergency triage concepts
- Manual DSA implementations
- Responsive Qt layouts
- Automated tests

## Important Design Decisions

1. **No SQL in GUI classes:** widgets call services, and repositories execute SQL.
2. **Roles are authorized in services:** hiding UI controls is not considered permission enforcement.
3. **Passwords are hashed:** no plaintext password is stored or logged.
4. **Appointments are historical data:** cancellation and account deactivation do not erase history.
5. **Double booking is prevented at both application and database levels:** application validation produces clear feedback, while a database constraint provides the final concurrency guard.
6. **Queue is FIFO:** patient arrival order determines ordinary queue order.
7. **DSA algorithms are separate:** demonstration implementations do not replace production operations with inefficient algorithms.
8. **Qt Charts is optional:** reports use it when available and retain a database-backed table view if unavailable.
9. **The first run requires administrator setup:** production code does not contain hardcoded credentials.

## Planned Implementation Sequence

- Phase 2: Qt/CMake setup and database initialization
- Phase 3: models and core OOP classes
- Phase 4: repositories
- Phase 5: authentication and permissions
- Phase 6: doctor, patient, and department CRUD
- Phase 7: appointments and schedules
- Phase 8: queues and medical records
- Phase 9: billing and reports
- Phase 10: DSA Learning Lab
- Phase 11: visual refinement
- Phase 12: tests, release packaging, and documentation
