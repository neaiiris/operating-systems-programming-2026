## Projekti 1: Unix Utilities (reverse)
C-ohjelma reverse.c, joka käyttää linked list rivien tallennukseen ja kääntää rivit käänteiseen järjestykseen. Rivit lisätään aina listan alkuun. Funktiolla getline() avulla ohjelma voi käsitellä eripituisia rivejä.
### Kääntäminen
```bash
gcc -o reverse reverse.c -Wall -Wextra
```
### Ohjelma käyttö

Vakiosyötteestä lukeminen:
```bash
./reverse
```
Tiedostosta lukeminen:
```bash
./reverse input.txt
```
Tiedostosta lukeminen ja kirjoitus (2 argumenttia)
```bash
./reverse input.txt output.txt
```
### Virheilmoitukset
Tiedostoa ei pystytä avaamaan
```bash
error: cannot open file 'input.txt'
```
Muistia ei pysytytä varaamaan
```bash
malloc failed
```
Liikaa argumentteja
```bash
usage: reverse <input> <output>
```
Syöte ja tulostiedosto ovat samat tiedostot
```bash
Input and output file must differ
```
