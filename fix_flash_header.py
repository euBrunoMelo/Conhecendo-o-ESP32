#!/usr/bin/env python3
import sys
import os

def fix_flash_header(bin_file):
    """Modifica o header do binário ESP32-S3 para 4MB"""
    if not os.path.exists(bin_file):
        print(f"Erro: Arquivo {bin_file} não encontrado!")
        return False
    
    with open(bin_file, 'rb') as f:
        data = bytearray(f.read())
    
    if len(data) < 4:
        print(f"Erro: Arquivo {bin_file} muito pequeno!")
        return False
    
    # Para ESP32-S3, o header tem formato específico
    # Byte 0: Magic byte (0xE9 para ESP32)
    # Byte 2: Flash size e modo
    # Bits 0-3: Flash size (0x0=1MB, 0x1=2MB, 0x2=4MB, 0x3=8MB, 0x4=16MB)
    # Bits 4-7: Flash frequency e modo
    
    original_byte2 = data[2]
    
    # Verificar se é um binário ESP32 válido
    if data[0] == 0xE9:
        # Para 4MB: bit pattern 0x02 nos bits inferiores
        # Manter os bits superiores (frequência e modo)
        # 0x02 = 4MB (bits 0-3), manter bits 4-7
        data[2] = (data[2] & 0xF0) | 0x02  # Força 4MB (0x02) mantendo frequência/modo
        print(f"Header modificado em {bin_file}")
        print(f"  Byte 2 original: 0x{original_byte2:02X}")
        print(f"  Byte 2 modificado: 0x{data[2]:02X}")
        print(f"  Flash size configurado: 4MB (0x02)")
    else:
        print(f"Aviso: {bin_file} não parece ser um binário ESP32 válido (magic byte: 0x{data[0]:02X})")
        return False
    
    with open(bin_file, 'wb') as f:
        f.write(data)
    
    return True

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print("Uso: python fix_flash_header.py <arquivo.bin>")
        sys.exit(1)
    
    success = fix_flash_header(sys.argv[1])
    sys.exit(0 if success else 1)
