#include <WiFi.h>
#include <WebServer.h>

// Configurações do Access Point
const char* ssid = "ESP32-AccessPoint";
const char* password = "12345678";  // Mínimo 8 caracteres

// Criar servidor web na porta 80
WebServer server(80);

// Página HTML simples
const char* htmlPage = R"(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Access Point</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            margin: 0;
            padding: 20px;
            display: flex;
            justify-content: center;
            align-items: center;
            min-height: 100vh;
        }
        .container {
            background: white;
            border-radius: 10px;
            padding: 30px;
            box-shadow: 0 10px 30px rgba(0,0,0,0.3);
            max-width: 500px;
            width: 100%;
        }
        h1 {
            color: #667eea;
            text-align: center;
            margin-bottom: 20px;
        }
        .info {
            background: #f5f5f5;
            padding: 15px;
            border-radius: 5px;
            margin: 10px 0;
        }
        .info strong {
            color: #764ba2;
        }
        .status {
            text-align: center;
            padding: 10px;
            border-radius: 5px;
            margin: 20px 0;
        }
        .online {
            background: #4caf50;
            color: white;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🌐 ESP32 Access Point</h1>
        <div class="status online">
            ✅ Conectado ao ESP32
        </div>
        <div class="info">
            <strong>SSID:</strong> ESP32-AccessPoint<br>
            <strong>IP do ESP32:</strong> 192.168.4.1<br>
            <strong>Status:</strong> Access Point Ativo
        </div>
        <div class="info">
            <strong>Dispositivos Conectados:</strong> %CLIENTS%<br>
            <strong>Uptime:</strong> %UPTIME% segundos
        </div>
    </div>
</body>
</html>
)";

// Função para lidar com a requisição da página principal
void handleRoot() {
    // Contar clientes conectados
    int clients = WiFi.softAPgetStationNum();
    
    // Calcular uptime
    unsigned long uptime = millis() / 1000;
    
    // Substituir placeholders no HTML
    String html = String(htmlPage);
    html.replace("%CLIENTS%", String(clients));
    html.replace("%UPTIME%", String(uptime));
    
    server.send(200, "text/html", html);
}

// Função para lidar com requisições não encontradas
void handleNotFound() {
    server.send(404, "text/plain", "Página não encontrada");
}

void setup() {
    // Inicializar Serial
    Serial.begin(115200);
    delay(1000);
    
    // Aguardar estabilização
    for(int i = 0; i < 10; i++) {
        Serial.print(".");
        delay(100);
    }
    Serial.println();
    
    Serial.println("\n=== Configurando ESP32 como Access Point ===");
    Serial.flush();
    
    // Configurar o ESP32 como Access Point
    WiFi.mode(WIFI_AP);
    delay(100);
    
    // Iniciar o Access Point
    bool apStarted = WiFi.softAP(ssid, password);
    delay(500);
    
    if (apStarted) {
        Serial.println("✅ Access Point iniciado com sucesso!");
        Serial.print("SSID: ");
        Serial.println(ssid);
        Serial.print("IP do Access Point: ");
        Serial.println(WiFi.softAPIP());
        Serial.print("Senha: ");
        Serial.println(password);
        Serial.flush();
    } else {
        Serial.println("❌ Erro ao iniciar Access Point!");
        Serial.flush();
        delay(1000);
        return;
    }
    
    // Configurar rotas do servidor web
    server.on("/", handleRoot);
    server.onNotFound(handleNotFound);
    
    // Iniciar servidor web
    server.begin();
    Serial.println("✅ Servidor web iniciado!");
    Serial.println("Conecte-se ao WiFi 'ESP32-AccessPoint' e acesse: http://192.168.4.1");
    Serial.flush();
}

void loop() {
    // Processar requisições do servidor web
    server.handleClient();
    
    // Mostrar status a cada 10 segundos
    static unsigned long lastStatus = 0;
    if (millis() - lastStatus > 10000) {
        lastStatus = millis();
        int clients = WiFi.softAPgetStationNum();
        Serial.print("Dispositivos conectados: ");
        Serial.println(clients);
        Serial.print("IP do Access Point: ");
        Serial.println(WiFi.softAPIP());
    }
}

