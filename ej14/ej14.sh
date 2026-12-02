#!/bin/bash
# Ejercicio 14: consultar cada 10 s el precio de bitcoin o ethereum en CoinGecko.
# Uso: ./ej14.sh bitcoin 0.5     (moneda y cantidad de monedas que se quiere valorar)
# Si el precio sube respecto a la lectura anterior se imprime en VERDE, si baja en ROJO.
# Para detenerlo: Ctrl + C

# --- 1) Validar los argumentos ---
if [ $# -ne 2 ]; then
    echo "Uso: $0 <bitcoin|ethereum> <cantidad>"
    exit 1
fi

moneda=$(echo "$1" | tr 'A-Z' 'a-z')    # pasa a minusculas
cantidad=$2

if [ "$moneda" != "bitcoin" ] && [ "$moneda" != "ethereum" ]; then
    echo "Moneda no valida. Use bitcoin o ethereum."
    exit 1
fi

# --- 2) Colores ANSI ---
VERDE='\033[0;32m'
ROJO='\033[0;31m'
NORMAL='\033[0m'        # vuelve al color normal

anterior=""             # precio de la lectura anterior (al inicio no hay)

# --- 3) Bucle infinito: consultar, comparar, mostrar, esperar 10 s ---
while true; do
    # curl -s descarga la respuesta sin barra de progreso. Respuesta: {"bitcoin":{"usd":97000}}
    respuesta=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=$moneda&vs_currencies=usd")

    # Extraemos el numero que sigue a "usd":
    precio=$(echo "$respuesta" | grep -o '"usd":[0-9.]*' | cut -d: -f2)

    if [ -z "$precio" ]; then
        echo "No se pudo obtener el precio (sin internet o limite de la API). Reintentando..."
        sleep 10
        continue
    fi

    # bash no compara decimales, por eso usamos awk para multiplicar y comparar
    valor=$(awk -v p="$precio" -v c="$cantidad" 'BEGIN { printf "%.2f", p * c }')

    color=$NORMAL
    if [ -n "$anterior" ]; then
        if awk -v a="$precio" -v b="$anterior" 'BEGIN { exit !(a > b) }'; then
            color=$VERDE        # subio
        elif awk -v a="$precio" -v b="$anterior" 'BEGIN { exit !(a < b) }'; then
            color=$ROJO         # bajo
        fi
    fi

    echo -e "${color}$(date +%H:%M:%S)  $moneda: \$$precio USD  |  $cantidad $moneda valen \$$valor USD${NORMAL}"

    anterior=$precio
    sleep 10
done
