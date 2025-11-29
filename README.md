# ESP32 Access Point

Projeto para configurar o ESP32-S3 como um Access Point WiFi, permitindo que outros dispositivos se conectem a ele.

## Funcionalidades

- ESP32 funciona como Access Point WiFi
- Servidor web embutido na porta 80
- Interface web moderna e responsiva
- Exibe informações sobre dispositivos conectados e uptime
- Monitoramento via Serial
- Configuração otimizada para ESP32-S3 com 4MB de flash

## Configuração

### Requisitos

- PlatformIO instalado
- ESP32-S3 DevKit (4MB flash, 2MB PSRAM)
- Cabo USB para conexão
- Python 3 (para scripts de upload)

### Instalação

1. Clone ou baixe este repositório
2. Abra o projeto no PlatformIO
3. Conecte o ESP32-S3 via USB
4. Compile e faça upload do código

### Compilar e Upload

#### Método 1: Script Automatizado (Recomendado)

Use o script batch que corrige automaticamente os headers para 4MB:

```bash
upload_fix_4mb.bat
```

Este script:
- Limpa a flash do ESP32
- Compila o código
- Corrige os headers dos binários para 4MB
- Faz o upload completo

#### Método 2: Comandos Manuais

```bash
# Compilar
pio run

# Upload
pio run -t upload

# Monitor Serial
pio run -t monitor
```

**Nota**: Se você tiver um ESP32-S3 com 4MB de flash, o upload padrão pode gerar um aviso sobre tamanho de flash. Use o script `upload_fix_4mb.bat` para garantir que os headers estejam corretos.

## Uso

1. Após o upload, o ESP32 criará um Access Point WiFi
2. Procure pela rede WiFi: **ESP32-AccessPoint**
3. Conecte-se usando a senha: **12345678**
4. Abra um navegador e acesse: **http://192.168.4.1**

**Importante**: O ESP32 funciona como Access Point local, não fornece acesso à internet. É uma rede isolada para comunicação com o dispositivo.

## Personalização

Você pode modificar as configurações no arquivo `src/main.cpp`:

- **SSID**: Nome da rede WiFi (linha 5)
- **Senha**: Senha do Access Point (linha 6) - mínimo 8 caracteres

## Informações Técnicas

- **IP do Access Point**: 192.168.4.1 (padrão do ESP32)
- **Porta do Servidor Web**: 80
- **Velocidade Serial**: 115200 baud
- **Flash Size**: 4MB (configurado)
- **Partições**: Customizadas para 4MB (ver `partitions.csv`)

## Estrutura do Projeto

```
esp32_felipe/
├── platformio.ini          # Configuração do PlatformIO
├── partitions.csv           # Tabela de partições para 4MB
├── upload_fix_4mb.bat      # Script de upload com correção de headers
├── fix_flash_header.py     # Script Python para corrigir headers dos binários
├── src/
│   └── main.cpp            # Código principal do Access Point
└── README.md               # Este arquivo
```

## Solução de Problemas

### Erro: "Detected size(4096k) smaller than the size in the binary image header(8192k)"

Este erro ocorre quando o ESP32 tem 4MB de flash mas o firmware foi compilado para 8MB. Solução:

1. Use o script `upload_fix_4mb.bat` que corrige automaticamente os headers
2. Ou execute manualmente:
   ```bash
   python fix_flash_header.py .pio\build\esp32-s3-devkitc-1\bootloader.bin
   python fix_flash_header.py .pio\build\esp32-s3-devkitc-1\firmware.bin
   ```

### Monitor Serial não mostra nada

O ESP32 pode estar funcionando mesmo sem saída no Serial. Verifique:
- Se a rede WiFi "ESP32-AccessPoint" aparece
- Se consegue acessar http://192.168.4.1

Se a rede aparecer, o ESP32 está funcionando corretamente.

## Licença

Este projeto é de código aberto e está disponível para uso livre.

