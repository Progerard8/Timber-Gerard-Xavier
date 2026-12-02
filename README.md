# Timber

Un clon simple del popular joc **Timberman**, desenvolupat durant les classes de programació utilitzant C++ i la llibreria SFML 3 per a gràfics, sons i interacció amb l'usuari.

## Contingut del repositori
- `TimberSFML3.cpp` - Bucle principal del joc (entrada, actualització i dibuix)
- `Constants.h` - Constants compartides (finestra, arbre, jugador, temps...)
- `NPC.h` / `NPC.cpp` - Entitats mòbils decoratives (núvols i abella)
- `Branches.h` / `Branches.cpp` - Lògica de les branques de l'arbre
- `HUD.h` / `HUD.cpp` - Textos de pantalla (puntuació, missatges, FPS i temps)
- `graphics/` - Carpeta amb els gràfics del joc
- `fonts/` - Carpeta amb la font utilitzada pels textos del joc
- `sound/` - Sons del joc (tallar, morir i temps esgotat)
- `main.cpp` / `main2.cpp` - Fitxers d'activitats anteriors (depuració dels NPC i primera versió); no formen part del projecte de Visual Studio

## Característiques
- Jugador que ha de tallar un arbre amb una destral canviant de costat segons on baixin els obstacles.
- Temps limitat amb barra de temps (cada tall en suma una mica, cada cop menys).
- Obstacles (branques) que poden matar el jugador.
- Entitats mòbils decoratives (núvols i abella).
- Tronc volant visualment quan el jugador talla.
- Marcador amb la puntuació en temps real.
- HUD amb FPS i temps restant.
- Sons en tallar, en morir i en acabar-se el temps.

## Controls
- **Enter** - Començar o reiniciar el joc.
- **Fletxa esquerra / dreta** - Tallar l'arbre des de l'esquerra o des de la dreta.
- **Esc** - Sortir del joc.

## Estructura del joc
- **Player** – Sprite que es mou a l'esquerra o a la dreta de l'arbre per tallar.
- **Branch** – Obstacles que fan perdre el joc si coincideixen amb el jugador.
- **NPC** – Entitats mòbils com els núvols i l'abella.
- **Log** – Tronc volant visual que apareix en tallar.
- **Time Bar** – Barra que mostra el temps restant.
- **HUD** – Puntuació, missatges i dades de FPS/temps.

## Compilació (Visual Studio 2022)
1. Tenir SFML 3.x (x64) a `C:\SFML64` (carpetes `include` i `lib`).
2. Obrir `Timber.sln` i triar la configuració **x64** (Debug o Release).
3. Copiar les DLL de SFML (`sfml-*-3.dll` o `sfml-*-d-3.dll`) al costat de l'executable.
4. Executar des de la carpeta del projecte perquè es trobin `graphics/`, `fonts/` i `sound/`.

## Millores
- [x] Afegir sons al morir el jugador, acabar-se el temps, etc.
- [x] Corregir error del jugador després de morir
- [x] Corregir errors amb els textos del HUD
- [x] Corregir error al tallar els troncs
- [x] Controlar la freqüència d'actualització de puntuació i FPS
- [x] Afegir HUD amb dades (FPS, temps)
- [x] Dividir el codi en mòduls
- [x] Corregir els controls (la fletxa esquerra ara posa el jugador a l'esquerra)
- [x] Afegir els gràfics que faltaven (`new_bee.png` i `new_axe.png`)
