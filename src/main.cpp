#include <Arduino.h>
#include <WiFi.h>
#include "conn.hpp"

WiFiClient client;

bool connWiFi();
bool connServer();

void setup() {
	Serial.begin(115200);
	connWiFi();
	connServer();
}

void loop() {
	if(WiFi.status() != WL_CONNECTED){
		Serial.println("WiFi connection lost: reconnecting...");
		connWiFi();
	}
	if(!client.connected()){
		Serial.println("Connection with server lost: reconnecting...");
		connServer();
	}

	if(client.available()){
		String data = client.readStringUntil(';');
		Serial.println(data);
	}
	delay(100);
}

bool connWiFi(){
	WiFi.begin(SSID, PASSWD);
	while(WiFi.status() != WL_CONNECTED){
		Serial.println("Couldn't connect to WiFi: retrying...");
		delay (300);
	}
	Serial.println("Connected to WiFi succesfully!");
	return true;
}

bool connServer(){
	while(!client.connect(HOST, PORT)){
		Serial.println("Couldn't connect to server: retrying...");
		delay(300);
	}
	Serial.println("Connected to server succesfully!");
	return true;
}