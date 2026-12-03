#!/bin/bash
# Borra los usuarios y grupos de prueba del ejercicio 11 (solo estos nombres).
sudo -v
for u in juanx maria12 robert0 jose9 arkan1 hopeX julia20 gr1c1a s4m; do
    sudo dscl . -delete /Users/"$u" 2>/dev/null
    sudo rm -r /Users/"$u" 2>/dev/null
done
for g in dev design IA; do
    sudo dseditgroup -o delete "$g" 2>/dev/null
done
echo "Listo: usuarios y grupos de prueba borrados."
