# huisstijl

Kader in de huisstijl van de M5Stack Cardputer Zero: een ncurses-programma
dat een kader over het volledige scherm tekent, met de programmanaam in een
uitsparing in de bovenrand en `q/ESC=afsluiten` in een uitsparing in de
onderrand. Verder doet het niets; q of ESC sluit het af.

Het kader wordt met gewone ASCII-tekens (`+`, `-`, `|`) getekend, niet met
`box()`/ACS: de CLI-terminal van de Cardputer kent die grafische tekens en de
REP-escape niet. Het programma kiest daarom zelf de terminfo-entry `cardputer`
(via `newterm()`, met terugval op `$TERM` als die entry ontbreekt) — je hoeft
dus geen `TERM=...` meer mee te geven:

```sh
make
./huisstijl
```

Bouwen op de Cardputer zelf (via SSH vanaf de uConsole):

```sh
scp huisstijl.c Makefile rogier@192.168.129.58:Cardputer/C/huisstijl/
ssh rogier@192.168.129.58 'make -C /home/rogier/Cardputer/C/huisstijl'
```
