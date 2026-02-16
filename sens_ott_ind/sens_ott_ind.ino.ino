
int SensorPinOttico = 6;    
int SensorPinInduttivo = 3; 

// Variabili di stato e conteggio
int contatoreMetalli = 0;
bool statoPrecedenteInduttivo = LOW; 

void setup() {
  Serial.begin(9600); 
  pinMode(SensorPinOttico, INPUT_PULLUP);  
  pinMode(SensorPinInduttivo, INPUT);     
  
  Serial.println("--- Sistema Avviato: Identificazione e Conteggio ---");
}

void loop() {
  int valOttico = digitalRead(SensorPinOttico);
  int valInduttivo = digitalRead(SensorPinInduttivo);

  // 1. Logica di distinzione materiale
  if (valOttico == LOW) { // Oggetto presente 
    
    if (valInduttivo == HIGH) { // Metallo rilevato 
      Serial.print("STATO: OGGETTO METALLICO"); 
      
      // 2. Logica di Conteggio 
      // Incrementa solo se prima l'induttivo era LOW (nuovo pezzo)
      if (statoPrecedenteInduttivo == LOW) {
        contatoreMetalli++;
        Serial.print(" ---> NUOVO PEZZO CONTEGGIATO! Totale: ");
        Serial.print(contatoreMetalli);
      }
      Serial.println(); // Va a capo
    } 
    else {
      // Oggetto presente ma non metallico 
      Serial.println("STATO: OGGETTO NON METALLICO"); 
    }
  } 
  else {
    // Nessun oggetto nel raggio dell'ottico 
    Serial.println("STATO: Nessun oggetto");
  }

  // Aggiornamento dello stato per il prossimo ciclo 
  statoPrecedenteInduttivo = valInduttivo;

  
  delay(200); 
}