#!/bin/bash
#!/bin/bash
# Ejercicio 12: estructura de archivos con propietarios, grupos y permisos

# 1. Grupos
for g in programacion desarrollo backend config disenio frontend codificacion; do sudo groupadd $g; done

# 2. Usuarios
for u in jos123 kat3 vert4 luck5 morx fros1; do sudo useradd -m -s /bin/bash $u; done

# 3. Carpetas y archivos
mkdir -p proyecto12 && cd proyecto12
mkdir obj source css html code resource
touch obj/program1.ooo obj/main.oo
touch source/main.c source/generate.c source/loads.c
touch css/style.css
touch html/index.html html/dashboard.html html/login.html
touch code/process.cpp code/bsp.java code/clear.py
touch resource/image1.png resource/image2.jpeg resource/image3.gif
touch config.rc

# 4. Propietario y grupo
sudo chown jos123:programacion obj
sudo chown jos123:desarrollo obj/program1.ooo
sudo chown kat3:backend obj/main.oo
sudo chown vert4:backend source
sudo chown luck5:backend source/main.c
sudo chown vert4:backend source/generate.c
sudo chown morx:programacion source/loads.c
sudo chown luck5:disenio css
sudo chown jos123:disenio css/style.css
sudo chown kat3:frontend html html/index.html
sudo chown luck5:frontend html/dashboard.html
sudo chown vert4:frontend html/login.html
sudo chown fros1:codificacion code
sudo chown luck5:programacion code/process.cpp
sudo chown jos123:programacion code/bsp.java
sudo chown fros1:programacion code/clear.py
sudo chown morx:disenio resource
sudo chown fros1:programacion resource/image1.png
sudo chown kat3:disenio resource/image2.jpeg
sudo chown morx:disenio resource/image3.gif
sudo chown vert4:config config.rc

# 5. Permisos
sudo chmod 777 obj
sudo chmod 775 obj/program1.ooo
sudo chmod 764 obj/main.oo
sudo chmod 744 source
sudo chmod 770 source/main.c
sudo chmod 755 source/generate.c
sudo chmod 665 source/loads.c
sudo chmod 756 css
sudo chmod 534 css/style.css
sudo chmod 755 html
sudo chmod 666 html/index.html
sudo chmod 764 html/dashboard.html
sudo chmod 655 html/login.html
sudo chmod 556 code
sudo chmod 766 code/process.cpp code/bsp.java
sudo chmod 765 code/clear.py
sudo chmod 732 resource
sudo chmod 654 resource/image1.png resource/image3.gif
sudo chmod 567 resource/image2.jpeg
sudo chmod 724 config.rc

# 6. Comprobar
sudo ls -lR
