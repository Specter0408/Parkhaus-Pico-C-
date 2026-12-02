# Code-Review – Parkhaus

|     Datei / Zeile     |                   Problem                     |       Vorschlag        |

| main.cpp, 18–22       | Magic Numbers für Winkel und Wartezeit        | Benannte Konstanten
| main.cpp, 37, 73–75   | Feste Zahlen zur Zeitumrechnung               | Zeitkonstanten
| main.cpp, 13–14       | Boolean-Namen wenig eindeutig                 | isPaid und isActive
| main.cpp, 52–57       | Registrierung direkt in der Schleife          | registerCar()
| main.cpp, 106–116     | Zahlungsabfrage mit Zahlungslogik vermischt   | readPaymentAmount()
| main.cpp, 36, 73      | Parkdauer mehrfach berechnet                  | getParkingDuration()
