@echo off
echo Creating test data files...
echo.

REM Create data directory if it doesn't exist
if not exist "data" mkdir data

REM Create stock.json
echo Creating stock.json...
(
echo {
echo   "medicines": [
echo     {"batch_id": "MED001", "name": "Paracetamol", "quantity": 500, "expiry_date": "2026-12-31"},
echo     {"batch_id": "MED002", "name": "Ibuprofen", "quantity": 300, "expiry_date": "2026-06-30"},
echo     {"batch_id": "MED003", "name": "Aspirin", "quantity": 400, "expiry_date": "2025-12-31"},
echo     {"batch_id": "MED004", "name": "Amoxicillin", "quantity": 200, "expiry_date": "2025-11-15"},
echo     {"batch_id": "MED005", "name": "Cetirizine", "quantity": 350, "expiry_date": "2027-03-20"}
echo   ]
echo }
) > data\stock.json

REM Create prescriptions.json
echo Creating prescriptions.json...
(
echo {
echo   "prescriptions": [
echo     {"id": "PRX0001", "patient_name": "John Doe", "medicine": "Paracetamol", "quantity": 10, "priority": 1, "timestamp": "2025-11-07 09:15:00"},
echo     {"id": "PRX0002", "patient_name": "Emma Wilson", "medicine": "Aspirin", "quantity": 8, "priority": 1, "timestamp": "2025-11-07 09:30:00"},
echo     {"id": "PRX0003", "patient_name": "Alice Johnson", "medicine": "Cetirizine", "quantity": 5, "priority": 3, "timestamp": "2025-11-07 10:30:00"}
echo   ]
echo }
) > data\prescriptions.json

REM Create transactions.json
echo Creating transactions.json...
(
echo {
echo   "transactions": [
echo     {"id": "TXN0001", "type": "ADD", "medicine": "Paracetamol", "quantity": 500, "timestamp": "2025-11-07 08:00:00"},
echo     {"id": "TXN0002", "type": "DISPENSE", "medicine": "Paracetamol", "quantity": 10, "timestamp": "2025-11-07 09:20:00"},
echo     {"id": "TXN0003", "type": "ADD", "medicine": "Ibuprofen", "quantity": 300, "timestamp": "2025-11-07 08:05:00"}
echo   ]
echo }
) > data\transactions.json

REM Create delivery_graph.json
echo Creating delivery_graph.json...
(
echo {
echo   "rooms": ["Pharmacy", "ICU", "Emergency", "Ward A", "Ward B"],
echo   "connections": [
echo     {"from": "Pharmacy", "to": "ICU", "weight": 50},
echo     {"from": "Pharmacy", "to": "Ward A", "weight": 30},
echo     {"from": "ICU", "to": "Emergency", "weight": 20},
echo     {"from": "Ward A", "to": "Ward B", "weight": 15}
echo   ]
echo }
) > data\delivery_graph.json

echo.
echo ========================================
echo   TEST DATA CREATED SUCCESSFULLY!
echo ========================================
echo.
echo Files created in data\ folder:
echo   - stock.json
echo   - prescriptions.json
echo   - transactions.json
echo   - delivery_graph.json
echo.
echo You can now start the server and test the website!
echo.
pause