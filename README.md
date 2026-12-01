# Brixel Battle

🇬🇧 [English](#-english) · 🇮🇹 [Italiano](#-italiano)

---

## 🇬🇧 English

**Brixel Battle** is a top-down, tile-based tank battle for 2 to 4 players, written in C for the [WASM-4](https://wasm4.org) fantasy console. Destroy bricks, dodge enemy fire, grab power-ups and be the last tank standing!

### Features

- **2–4 players** (local gamepads or WASM-4 netplay), with a lobby to join the match.
- **Tile-based movement**: tanks move one 8×8 tile at a time on a 20×18 symmetric map.
- **Destructible terrain**: bricks (`#`) are destroyed by bullets, steel (`S`) is indestructible.
- **One-hit kills**: a single bullet destroys a tank (unless it is shielded).
- **Power-ups** spawning randomly every 7 seconds:
  | Bonus | Effect |
  |-------|--------|
  | 🛡️ Shield | Absorbs one hit (up to 10 seconds) |
  | 🔫 Rapid fire | Up to 3 bullets on screen and a much shorter cooldown (10 seconds) |
  | ➡️ Speed | Doubles the tank speed (10 seconds) |
- **Scores and records**: kills are counted during the match, and each player's best score is saved in the cart's persistent storage.
- Each tank shows **1 to 4 dots** on its body to identify the player number.

### Controls

| Input | Action |
|-------|--------|
| D-pad / arrows | Move (one tile per step) |
| `X` (Button 1) | Shoot (hold to keep firing). In the lobby: join the match |
| `Z` (Button 2) | In the lobby (Player 1 only): start the match. On the game over screen (any player): go back to the lobby |

For the key bindings of players 2–4 and for netplay, see the [WASM-4 documentation](https://wasm4.org/docs).

### How to play

1. In the lobby, every player presses **X** to join (status changes from `WAITING` to `READY`).
2. Player 1 must be ready, and at least **2 players** must be ready. Then Player 1 presses **Z** to start.
3. Tanks start in the four corners of the map. Shoot your opponents and use the bricks as cover.
4. The last tank alive wins the match. If everyone is destroyed at the same time, it's a draw.
5. Press **Z** on the game over screen to return to the lobby and play again.

### Building

Make sure you have installed the WASM-4 toolchain (see the [quickstart guide](https://wasm4.org/docs/getting-started/setup?code-lang=c#quickstart)), then build the cart with:

```shell
make
```

and run it with:

```shell
w4 run build/cart.wasm
```

### Project structure

The `Makefile` is in the root folder, all the source files are in `src/`.

| File | Description |
|------|-------------|
| `main.c` | Entry points (`start`, `update`), palette setup and gamepad input polling |
| `game.c / game.h` | Game state machine: lobby, match, game over, win condition |
| `tank.c / tank.h` | Tanks: movement, drawing, collisions between tanks, bonus timers |
| `bullet.c / bullet.h` | Bullets: firing, cooldown, collisions with tiles and tanks |
| `map.c / map.h` | Symmetric map generation, tile sprites, brick destruction |
| `bonus.c / bonus.h` | Power-up spawning (xorshift RNG), pickup and drawing |
| `score.c / score.h` | Scores, records and persistent storage |
| `config.h` | Global constants (map size, speeds, bonus timings) and shared types |
| `wasm4.h` | WASM-4 API header |

### Customization

Most gameplay parameters can be tweaked in `config.h`:

- `TANK_SPEED`, `BULLET_SPEED`: movement speeds (pixels per frame).
- `BONUS_INTERVAL`: frames between bonus spawns (default `420` = 7 s at 60 FPS).
- `BONUS_DURATION`: how long a bonus lasts (default `600` = 10 s).

The map layout is defined in `map.c` (`INITAL_MAP`): only the top-left quadrant is written, and it is mirrored to the other three.

### Links

- [WASM-4 Documentation](https://wasm4.org/docs)
- [Snake Tutorial](https://wasm4.org/docs/tutorials/snake/goal)
- [WASM-4 on GitHub](https://github.com/aduros/wasm4)

---

## 🇮🇹 Italiano

**Brixel Battle** è un gioco di battaglie tra carri armati con vista dall'alto, basato su tile, per 2–4 giocatori, scritto in C per la console fantasy [WASM-4](https://wasm4.org). Distruggi i mattoni, schiva i colpi nemici, raccogli i potenziamenti e sii l'ultimo carro rimasto in campo!

### Caratteristiche

- **2–4 giocatori** (gamepad locali o netplay di WASM-4), con una lobby per unirsi alla partita.
- **Movimento a tile**: i carri si spostano di una tile 8×8 alla volta su una mappa simmetrica di 20×18.
- **Terreno distruttibile**: i mattoni (`#`) vengono distrutti dai proiettili, l'acciaio (`S`) è indistruttibile.
- **Eliminazione con un colpo**: un solo proiettile distrugge un carro (a meno che non abbia lo scudo).
- **Bonus** che compaiono casualmente ogni 7 secondi:
  | Bonus | Effetto |
  |-------|---------|
  | 🛡️ Scudo | Assorbe un colpo (fino a 10 secondi) |
  | 🔫 Fuoco rapido | Fino a 3 proiettili contemporanei e cooldown molto più breve (10 secondi) |
  | ➡️ Velocità | Raddoppia la velocità del carro (10 secondi) |
- **Punteggi e record**: le uccisioni vengono contate durante la partita e il miglior punteggio di ogni giocatore viene salvato nella memoria persistente della cartuccia.
- Ogni carro mostra **da 1 a 4 puntini** sul corpo per indicare il numero del giocatore.

### Controlli

| Input | Azione |
|-------|--------|
| D-pad / frecce | Movimento (una tile per volta) |
| `X` (Pulsante 1) | Spara (tieni premuto per sparare di continuo). Nella lobby: unisciti alla partita |
| `Z` (Pulsante 2) | Nella lobby (solo Giocatore 1): avvia la partita. Nella schermata di fine partita (qualsiasi giocatore): torna alla lobby |

Per i tasti dei giocatori 2–4 e per il netplay consulta la [documentazione di WASM-4](https://wasm4.org/docs).

### Come si gioca

1. Nella lobby ogni giocatore preme **X** per unirsi (lo stato passa da `WAITING` a `READY`).
2. Il Giocatore 1 deve essere pronto e devono esserci almeno **2 giocatori** pronti. Poi il Giocatore 1 preme **Z** per iniziare.
3. I carri partono dai quattro angoli della mappa. Colpisci gli avversari e usa i mattoni come copertura.
4. L'ultimo carro in vita vince la partita. Se tutti vengono distrutti contemporaneamente, è un pareggio.
5. Premi **Z** nella schermata di fine partita per tornare alla lobby e rigiocare.

### Compilazione

Assicurati di aver installato la toolchain di WASM-4 (vedi la [guida rapida](https://wasm4.org/docs/getting-started/setup?code-lang=c#quickstart)), poi compila la cartuccia con:

```shell
make
```

ed eseguila con:

```shell
w4 run build/cart.wasm
```

### Struttura del progetto

Il `Makefile` si trova nella cartella principale, tutti i file sorgente sono in `src/`.

| File | Descrizione |
|------|-------------|
| `main.c` | Punti d'ingresso (`start`, `update`), impostazione della palette e lettura degli input dei gamepad |
| `game.c / game.h` | Macchina a stati del gioco: lobby, partita, fine partita, condizione di vittoria |
| `tank.c / tank.h` | Carri: movimento, disegno, collisioni tra carri, timer dei bonus |
| `bullet.c / bullet.h` | Proiettili: sparo, cooldown, collisioni con tile e carri |
| `map.c / map.h` | Generazione della mappa simmetrica, sprite delle tile, distruzione dei mattoni |
| `bonus.c / bonus.h` | Generazione dei bonus (RNG xorshift), raccolta e disegno |
| `score.c / score.h` | Punteggi, record e memoria persistente |
| `config.h` | Costanti globali (dimensione mappa, velocità, durata bonus) e tipi condivisi |
| `wasm4.h` | Header delle API di WASM-4 |

### Personalizzazione

La maggior parte dei parametri di gioco si può modificare in `config.h`:

- `TANK_SPEED`, `BULLET_SPEED`: velocità di movimento (pixel per frame).
- `BONUS_INTERVAL`: frame tra un bonus e l'altro (predefinito `420` = 7 s a 60 FPS).
- `BONUS_DURATION`: durata di un bonus (predefinito `600` = 10 s).

Il layout della mappa è definito in `map.c` (`INITAL_MAP`): si scrive solo il quadrante in alto a sinistra e viene specchiato negli altri tre.

### Link

- [Documentazione di WASM-4](https://wasm4.org/docs)
- [Tutorial Snake](https://wasm4.org/docs/tutorials/snake/goal)
- [WASM-4 su GitHub](https://github.com/aduros/wasm4)
