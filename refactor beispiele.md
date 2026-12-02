## Beispiel 1: variables

vorher:
servo.write(90);
delay(10000);
servo.write(0);


Nachher:
servo.write(GATE_OPEN_ANGLE);
delay(GATE_OPEN_TIME_MS);
servo.write(GATE_CLOSED_ANGLE);

## Beispiel 2: zahlungs abfrage

Vorher wurde der Betrag direkt in payCar() eingelesen. Nachher übernimmt readPaymentAmount() dieselbe Eingabe inklusive Kommaersetzung:

float amount = readPaymentAmount();