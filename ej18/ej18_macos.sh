#!/bin/bash
# Ejercicio 18 (macOS), version del ejercicio 11 de Linux: crear los grupos dev, design, IA y 9 usuarios con sus grupos.
# En macOS NO existen useradd ni groupadd. Los usuarios viven en "Directory Services"
# (no en /etc/passwd) y se manejan con dscl (usuarios) y dseditgroup (grupos).
# Uso: bash ej18_macos.sh        (te pide tu clave de administrador una vez)
# Para borrar todo lo creado: bash limpiar_macos.sh

if [ "$(uname)" != "Darwin" ]; then
    echo "Este script es solo para macOS."
    exit 1
fi

read -s -p "Clave que tendran las cuentas de prueba: " CLAVE
echo
sudo -v                     # pide la clave de administrador y la recuerda unos minutos

# --- 1) Crear los grupos ---
for g in dev design IA; do
    sudo dseditgroup -o create "$g"
done

# --- 2) Funcion que crea un usuario y lo agrega a sus grupos ---
# Uso: crear_usuario nombre grupo1 grupo2 ...
crear_usuario() {
    nombre=$1
    shift
    # siguiente UID libre: el mayor UID existente + 1
    uid=$(dscl . -list /Users UniqueID | awk '{print $2}' | sort -n | tail -1)
    uid=$((uid + 1))

    sudo dscl . -create /Users/"$nombre"
    sudo dscl . -create /Users/"$nombre" UserShell /bin/zsh
    sudo dscl . -create /Users/"$nombre" RealName "$nombre"
    sudo dscl . -create /Users/"$nombre" UniqueID "$uid"
    sudo dscl . -create /Users/"$nombre" PrimaryGroupID 20        # 20 = staff, el grupo normal en macOS
    sudo dscl . -create /Users/"$nombre" NFSHomeDirectory /Users/"$nombre"
    sudo dscl . -passwd /Users/"$nombre" "$CLAVE"
    sudo mkdir -p /Users/"$nombre"
    sudo chown "$nombre":staff /Users/"$nombre"

    for g in "$@"; do
        sudo dseditgroup -o edit -a "$nombre" -t user "$g"        # agrega al grupo
    done
    echo "Usuario $nombre creado (UID $uid) en: $*"
}

# --- 3) Los 9 usuarios segun la figura ---
crear_usuario juanx
crear_usuario maria12
crear_usuario robert0 design IA
crear_usuario jose9   design
crear_usuario arkan1  design
crear_usuario hopeX   IA dev design
crear_usuario julia20 IA
crear_usuario gr1c1a  IA
crear_usuario s4m     IA

# juanx y maria12 pertenecen a dev
sudo dseditgroup -o edit -a juanx  -t user dev
sudo dseditgroup -o edit -a maria12 -t user dev

# --- 4) Verificacion ---
echo; echo "== Usuarios (id) =="
for u in juanx maria12 robert0 jose9 arkan1 hopeX julia20 gr1c1a s4m; do id "$u"; done
echo; echo "== Grupos =="
for g in dev design IA; do dscl . -read /Groups/$g GroupMembership; done
