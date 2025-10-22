  #include <Arduino.h>
  #include <DHT.h>
  #include <WiFiS3.h>

  #define DHTPIN 2
  #define DHTTYPE DHT11

  //Wi-Fi credentials
  const char* ssid = "<YOUR_SSID>";
  const char* password = "<YOUR_PASSWORD>";

  WiFiSSLClient client;  // Use SSL for HTTPS

  DHT dht(DHTPIN, DHTTYPE);

  const char* host = "<YOUR_SERVER_URL>";
  const int port = 443; // if using https


  //forward declare functions
  void uploadTemperatureData(float temperature);
  void uploadHumidityData(float humidity);

  void setup() {
    Serial.begin(9600);
    while (!Serial);

    Serial.print("Connecting to WiFi...");
    
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print("WiFi status: ");
        Serial.println(WiFi.status());
        delay(500);  // half-second
    }

    Serial.println("\n✅ Connected to WiFi!");
    
    dht.begin();
  }

  void loop() {

    delay(2000);

    int temperature = round(dht.readTemperature());
    int humidity = round(dht.readHumidity());

    static int lastTemperature = 0;
    static int lastHumidity = 0;
    
    //upload temperature to db if there is a reading of a new temperature
    if(lastTemperature != temperature){
      lastTemperature = temperature;
      Serial.println("Temperature changed, uploading to db");
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" °C\t");
      uploadTemperatureData(temperature);
    }

    //upload humidity to db if there is a reading of a new temperature
    if(lastHumidity != humidity){
      lastHumidity = humidity;
      Serial.println("Humidity changed, uploading to db");
      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
      uploadHumidityData(humidity);
    }
  }

  void uploadHumidityData(float humidity) {
    const char* endpoint = "/humidity/uploadHumidity";
    
    String json = "{\"humidity\":"+String(humidity) + "}";

    Serial.println("📡 Connecting to Appwrite Function...");

    if (client.connect(host, port)) {
      client.print(String("POST ") + endpoint + " HTTP/1.1\r\n");
      client.print(String("Host: ") + host + "\r\n");
      client.print("Content-Type: application/json\r\n");
      client.print(String("Content-Length: ") + json.length() + "\r\n");
      client.print("Connection: close\r\n\r\n");
      client.print(json);
    } else {
      Serial.println("❌ Connection failed!");
      return;
    }

    unsigned long timeout = millis();
    String response = "";

    while (client.connected() && millis() - timeout < 10000) {
      while (client.available()) {
        char c = client.read();
        response += c;
        timeout = millis();
      }
    }

    client.stop();

    Serial.println("📩 Full Server Response:");
    Serial.println("------------------------------------------------");
    Serial.println(response);
    Serial.println("------------------------------------------------");
    Serial.println("🔌 Disconnected.");
  }

  void uploadTemperatureData(float temperature) {
    const char* endpoint = "/temperature/uploadTemperature";
    
    String json = "{\"temperature\":"+String(temperature) + "}";

    Serial.println("📡 Connecting to Appwrite Function...");

    if (client.connect(host, port)) {
      client.print(String("POST ") + endpoint + " HTTP/1.1\r\n");
      client.print(String("Host: ") + host + "\r\n");
      client.print("Content-Type: application/json\r\n");
      client.print(String("Content-Length: ") + json.length() + "\r\n");
      client.print("Connection: close\r\n\r\n");
      client.print(json);
    } else {
      Serial.println("❌ Connection failed!");
      return;
    }

    unsigned long timeout = millis();
    String response = "";

    while (client.connected() && millis() - timeout < 10000) {
      while (client.available()) {
        char c = client.read();
        response += c;
        timeout = millis();
      }
    }

    client.stop();

    Serial.println("📩 Full Server Response:");
    Serial.println("------------------------------------------------");
    Serial.println(response);
    Serial.println("------------------------------------------------");
    Serial.println("🔌 Disconnected.");
  }

