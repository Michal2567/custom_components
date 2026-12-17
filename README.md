# Wave Light pro ESPHome

[Otevřít simulaci](simulace.html) · [Příklad zapojení](examples/loznice.yaml)

Komponenta nabízí jednu RGB entitu. Zápis pixelů obsluhuje interní esp32_rmt_led_strip.
Příklad odpovídá ložnici s WS2815, GPIO23, 141 LED, pořadím RGB a vypínačem na GPIO4.
Je to samostatný příklad bez Wi-Fi, API, OTA a hesel. Nenahrávej jej jako náhradu celého zařízení.
Při budoucí integraci zachovej síťové nastavení a uprav cestu ke components.
Původní Smart Wipe, shutdown_logic a Shutdown Trigger už v příkladu nejsou.
V Adaptive Lighting bude po migraci potřeba zkontrolovat skutečné ID veřejné entity.

## Chování

Každá změna zapnuto/vypnuto vyšle další hranu od stejného konce. Jejich rozdíl
vytváří putující pulz. Velmi krátký pulz nedosáhne plného jasu. Od stisknutí
VYP do zhasnutí poslední diody uplyne nastavená doba. HA mezitím ukazuje
cílový stav. Změny RGB a jasu se prolínají globálně po 150 ms bez nové hrany.
Rozpracovaná sekvence si ponechá svou rychlost, aby se vlny nepředběhly.

- duration_number udává sekundy v rozsahu 0,5 až 10. Příklad začíná na 2,5 s.
- edge_width je šířka plynulé hrany v LED, výchozí hodnota 20.
- reverse obrací směr obou hran. Směr a šířku nastavuje YAML.
- Vykreslení probíhá nejvýše po 10 ms podle rychlosti hlavní smyčky.
  Po doběhu komponenta svou smyčku uspí. Fronta má 1 002 časových značek.
  Při přeplnění sloučí poslední protichůdnou dvojici.

Interní výstup je vyhrazen pouze pro tuto komponentu. Zápis set_raw obchází
jas, gamu i barevnou korekci interního světla. Gamu a jas aplikuje veřejná RGB entita.

## Lokální ověření

Spusť python tests/preview.py s g++ v PATH. Skript spustí C++ testy a z výstupu
vytvoří samostatný HTML soubor bez síťových požadavků. Testy pokrývají časování
hran, směry, přetečení millis(), krátké pulzy, opakované povely a zahlcení fronty.
Simulace vykresluje úroveň jasu z wave.h. Nesimuluje fyzické časování RMT,
síťové zpoždění HA, elektrické vlastnosti pásku ani podání barev.

Adaptér prošel syntaktickou kontrolou C++20 proti hlavičkám ESPHome 2026.12.1
s minimálními definicemi pro hostitele. Plný překlad pro ESP32 a zkouška na
pásku zůstávají na později.
