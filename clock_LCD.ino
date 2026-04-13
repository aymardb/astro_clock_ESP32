#include <Wire.h>
#include <LiquidCrystal_I2C.h>  // Bibliothèque LCD I2C
#include <WiFi.h>
#include <WebServer.h>
#include <Ticker.h>

// Configuration du WiFi en mode Point d’Accès
const char* ssid = "ESP32_Horloge_Pytheas";
const char* password = "31415926535";

// Serveur Web sur le port 80
WebServer server(80);

// Paramètres pour chaque type de temps
unsigned long msCounter1 = 0;  // Compteur de millisecondes global
unsigned long msCounter2 = 0;  // Compteur de millisecondes global
unsigned long msCounter3 = 0;  // Compteur de millisecondes global

int hours1 = 12, minutes1 = 0, seconds1 = 0; // Heure 1 (seconde normale : 1000 ms)
int hours2 = 12, minutes2 = 0, seconds2 = 0; // Heure 2 (seconde rapide : 900 ms)
int hours3 = 12, minutes3 = 0, seconds3 = 0; // Heure 3 (seconde lente : 1100 ms)

unsigned long secondDef1 = 1000; // Seconde USI : 1000 ms
unsigned long secondDef2 = 997;  // Seconde siderale : 900 ms
unsigned long secondDef3 = 1030; // Seconde lunaire : 1100 ms

// Oscillateur milliseconde de reference 
Ticker clockTicker; // Timer pour incrémenter les millisecondes

// Initialisation de l'écran LCD 16x2 avec I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);  

// Fonction pour mettre à jour les heures
void updateTime() {
  // Incrémenter les millisecondes globales
  msCounter1++;  
  msCounter2++;
  msCounter3++;

  // Gestion du temps pour l'heure locale
  if (msCounter1 >= secondDef1) {
    msCounter1 = 0;  // Réinitialiser le compteur de millisecondes
    seconds1++;
    if (seconds1 >= 60) {
      seconds1 = 0;
      minutes1++;
    }
    if (minutes1 >= 60) {
      minutes1 = 0;
      hours1++;
    }
    if (hours1 >= 24) {
      hours1 = 0;
    }
  }

  // Gestion du temps pour l'heure siderale
  if (msCounter2 >= secondDef2) {
    msCounter2 = 0;  // Réinitialiser le compteur de millisecondes
    seconds2++;
    if (seconds2 >= 60) {
      seconds2 = 0;
      minutes2++;
    }
    if (minutes2 >= 60) {
      minutes2 = 0;
      hours2++;
    }
    if (hours2 >= 24) {
      hours2 = 0;
    }
  }

  // Gestion du temps pour l'heure lunaire
  if (msCounter3 >= secondDef3) {
    msCounter3 = 0;  // Réinitialiser le compteur de millisecondes
    seconds3++;
    if (seconds3 >= 60) {
      seconds3 = 0;
      minutes3++;
    }
    if (minutes3 >= 60) {
      minutes3 = 0;
      hours3++;
    }
    if (hours3 >= 24) {
      hours3 = 0;
    }
  }

  // Affichage des heures sur l'écran LCD
  lcd.clear();  // Effacer l'écran

  // Affichage sur la première ligne (Heure légale et sidérale)
  lcd.setCursor(0, 0); // Ligne 0
  lcd.print("Legale: ");
  lcd.print(hours1);
  lcd.print(":");
  lcd.print(minutes1);
  lcd.print(":");
  lcd.print(seconds1);
  lcd.setCursor(0, 1); // Ligne 1
  lcd.print("Siderale: ");
  lcd.print(hours2);
  lcd.print(":");
  lcd.print(minutes2);
  lcd.print(":");
  lcd.print(seconds2);
  
  delay(1000); // Attendre 1 seconde avant de passer à la ligne suivante

  // Effacer et afficher l'heure lunaire
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Lunaire: ");
  lcd.print(hours3);
  lcd.print(":");
  lcd.print(minutes3);
  lcd.print(":");
  lcd.print(seconds3);
}

String htmlPage() {
  char timeString1[64], timeString2[64], timeString3[64];
  sprintf(timeString1, "%02d:%02d:%02d", hours1, minutes1, seconds1);
  sprintf(timeString2, "%02d:%02d:%02d", hours2, minutes2, seconds2);
  sprintf(timeString3, "%02d:%02d:%02d", hours3, minutes3, seconds3);

  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  html += "<meta http-equiv='refresh' content='1'>";
  html += "<title>Heures ESP32</title></head><body>";
  html += "<h1>Heure legale</h1><h2>" + String(timeString1) + "</h2>";
  html += "<h1>Heure siderale</h1><h2>" + String(timeString2) + "</h2>";
  html += "<h1>Heure lunaire</h1><h2>" + String(timeString3) + "</h2>";
  html += "</body></html>";

  return html;
}

void handleRoot() {
  server.send(200, "text/html", htmlPage());
}

void setup() {
  Serial.begin(115200);
  Serial.println("Démarrage du convecteur spatio-temporel!");

  // Lancer le Wi-Fi en mode Point d’Accès
  WiFi.softAP(ssid, password);
  Serial.println("De Lorean démarrée !");
  Serial.print("Nom du réseau : "); Serial.println(ssid);
  Serial.print("IP de l'ESP : "); Serial.println(WiFi.softAPIP());

  // Configurer le serveur
  server.on("/", handleRoot);
  server.begin();
  Serial.println("Marty! Je suis de retour du futur!");

  // Initialiser l'écran LCD
  lcd.begin(16, 2);
  lcd.backlight();  // Allumer le rétro éclairage

  // Initialiser le timer matériel pour incrémenter les millisecondes
  clockTicker.attach(0.001, updateTime); // Appeler updateTime toutes les 1 ms
}

void loop() {
  server.handleClient();
}

