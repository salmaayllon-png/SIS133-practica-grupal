#!/bin/bash
# Ejercicio 13: adivinar el sistema operativo de un servidor usando ping y el TTL.
# Uso: ./ej13.sh 8.8.8.8
#
# Idea: cada sistema operativo envia los paquetes con un TTL inicial distinto
# (Linux/Unix/macOS = 64, Windows = 128, equipos de red = 255). Por cada salto
# (router) el TTL baja 1; por eso se compara por RANGOS, no por un valor exacto.

if [ $# -ne 1 ]; then
    echo "Uso: $0 <direccion IP>"
    exit 1
fi

ip=$1

# ping -c 1 manda un solo paquete. El tiempo limite se escribe distinto en macOS (-t) y Linux (-W)
if [ "$(uname)" = "Darwin" ]; then
    salida=$(ping -c 1 -t 3 "$ip" 2>/dev/null)
else
    salida=$(ping -c 1 -W 3 "$ip" 2>/dev/null)
fi

# De la salida buscamos "ttl=NN" y nos quedamos solo con el numero
ttl=$(echo "$salida" | grep -o -i "ttl=[0-9]*" | cut -d= -f2)

if [ -z "$ttl" ]; then
    echo "El servidor $ip no respondio al ping."
    exit 1
fi

# Elegimos el SO segun el rango del TTL
if [ "$ttl" -le 64 ]; then
    so="Linux / Unix / macOS"
elif [ "$ttl" -le 128 ]; then
    so="Windows"
else
    so="Equipo de red o Solaris"
fi

echo "IP: $ip"
echo "TTL recibido: $ttl"
echo "Sistema operativo probable: $so"
