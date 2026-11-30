

#include <Keypad.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// ==========================================
// 1. VARIABLES GLOBALES Y CONFIGURACIÓN
// ==========================================
const byte r = 4; // Filas
const byte c = 4; // Columnas

int turnoJugador = 1; 

String notas[9] = {"DO", "RE", "MI", "FA", "SOL", "LA", "SI", "DO'", "RE'"};

int hz[] = {262, 294, 330, 349, 392, 440, 494, 523, 587};

// Pines de salida (PWM)
const int pinR = 13; 
const int pinG = 3;
const int pinB = 2;
const int pinBuzzer = 12;


int s1[4];
int s2[6];

int color[9][3] = {
  {255, 0, 0},   //rojo 1
  {0, 255, 0},   //verde 2
  {0, 0, 255},   //azul 3
  {255, 255, 0}, //amarillo 4
  {255, 0, 128}, //rosado 5
  {128, 0, 128}, //morado 6
  {0, 255, 255}, //celeste 7 
  {255, 255, 255}, // blanco 8
  {128, 128, 128}  // cafe 9
};

char t[r][c] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte pinsr[r] = {11, 10, 9, 8}; 
byte pinsc[c] = {7, 6, 5, 4}; 

Keypad tc = Keypad(makeKeymap(t), pinsr, pinsc, r, c);

// Configuración de la pantalla LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ==========================================
// 2. SETUP
// ==========================================
void setup() {
  pinMode(pinBuzzer, OUTPUT); 
  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);

  randomSeed(analogRead(A3)); 
  Serial.begin(9600);

  // Inicializar el LCD
  lcd.init();
  lcd.backlight();
  
  // Mensaje de bienvenida en el LCD
  lcd.clear();
  lcd.setCursor(0, 0); 
  lcd.print("Juego Memoria");
  delay(2000);

  lcd.clear();
  delay (200);
  lcd.setCursor(0,0);
  lcd.print("Seleccione Nivel: ");
  lcd.setCursor(0,1);
  lcd.print("A , B , C , D");
}

// ==========================================
// 3. LOOP PRINCIPAL
// ==========================================
void loop() {
  char tp = tc.getKey();
   
  if (tp != NO_KEY) {
    if (tp >= 'A' && tp <= 'D') {
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("NIVEL ");
      lcd.print(tp);
      lcd.setCursor(0,1);
      lcd.print("SELECCIONADO");

      generarNivel(tp);
      imprimirTrampa(tp);
      
      bool alguienGano = false; 
      
      while (alguienGano == false) {
        
        delay(1000); 
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Jugador ");
        lcd.print(turnoJugador);
        lcd.setCursor(0, 1);
        lcd.print("Memoriza...");
        
        mostrarNivel(tp); 
        
        while(tc.getKey() != NO_KEY) { delay(10); } 
        
        alguienGano = juego(tp);
        
        if (alguienGano == false) {
          if (turnoJugador == 1) {
            turnoJugador = 2;
          } else {
            turnoJugador = 1;
          }
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Cambio de turno!");
          lcd.setCursor(0, 1);
          lcd.print("Va el Jugador ");
          lcd.print(turnoJugador);
          
          delay(1000); 
        }
      } 
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("!GANO JUGADOR ");
      lcd.print(turnoJugador);
      lcd.print("!");
      delay (3000);
      lcd.clear();
      
      lcd.setCursor(0,0);
      lcd.print("Seleccione Nivel: ");
      lcd.setCursor(0,1);
      lcd.print("A , B , C , D");
      
    } 
    else {
      repTono(tp);
    }
  }
}

// ==========================================
// 4. FUNCIONES DE LÓGICA Y JUEGO
// ==========================================

void generarNivel(char tecla) {
  if (tecla == 'A' || tecla == 'B'){
    for (int i=0; i<4; i++){
      s1[i] = random(0,9);
    }
  }
  else if (tecla == 'C' || tecla == 'D'){
    for (int i=0; i<6; i++){
      s2[i] = random(0,9);
    }
  }
}

void mostrarNivel(char tecla) {
  int largo = (tecla == 'A' || tecla == 'B') ? 4 : 6;
  for (int i=0; i<largo; i++){
    int numeroActual = (tecla == 'A' || tecla == 'B') ? s1[i] : s2[i];
    
    tone(pinBuzzer, hz[numeroActual], 500);
    luz(numeroActual); // ¡Ahora sí recibe un número correcto del 0 al 8!

    if (tecla == 'A' || tecla == 'C') {
      delay (1500);
    } else {
      delay(800); 
    }
  }
}

bool juego(char t) {
  int largo = (t == 'A' || t == 'B') ? 4 : 6;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Turno Jugador ");
  lcd.print(turnoJugador);
  lcd.setCursor(0, 1); 

  for (int i = 0; i < largo; i++){
    char teclaPulsada = tc.waitForKey(); 
    
    if (teclaPulsada >= '1' && teclaPulsada <= '9') {
      
      // Convertimos la tecla presionada (ej: '1') en un índice matemático (ej: 0)
      int numeroPulsado = teclaPulsada - '1'; 
      
      repTono(teclaPulsada); 
      
      // Llamamos a la luz usando el índice matemático
      luz(numeroPulsado); 
      
      lcd.print(notas[numeroPulsado]);
      
      delay(500);
      lcd.setCursor(0, 1);             
      lcd.print("                ");   
      lcd.setCursor(0, 1);             

      int numeroCorrecto = (t == 'A' || t == 'B') ? s1[i] : s2[i];

      if (numeroPulsado != numeroCorrecto) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("!TE EQUIVOCASTE!");
        
        analogWrite(pinR, 0); 
        analogWrite(pinG, 0);
        analogWrite(pinB, 0);
        
        tone(pinBuzzer, 150, 800); 
        delay(1500);
        return false; 
      }
    } 
    else {
      i--; 
    }
  }
  delay (1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("!NIVEL SUPERADO!");
  tone(pinBuzzer, 600, 150); delay(150); 
  tone(pinBuzzer, 800, 300);
  delay(1500);
  
  return true; 
}

// ==========================================
// 5. FUNCIONES AUXILIARES
// ==========================================

// Devuelta a la normalidad: Recibe un número (int) del 0 al 8
void luz(int s){
  analogWrite(pinR, color[s][0]); 
  analogWrite(pinG, color[s][1]);
  analogWrite(pinB, color[s][2]);
  delay(600); 
  analogWrite(pinR, 0); 
  analogWrite(pinG, 0);
  analogWrite(pinB, 0);
  delay(200); 
}

void repTono(char tecla) {
  if (tecla >= '1' && tecla <= '9') {
    int i = tecla - '1'; 
    tone(pinBuzzer, hz[i], 500);
  }
} 




















