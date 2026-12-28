## Projekti 2: Unix Utilities
### Kääntäminen
```bash
gcc -o my-cat my-cat.c -Wall -Werror
```
```bash
gcc -o my-grep my-grep.c -Wall -Werror
```
```bash
gcc -o my-zip my-zip.c -Wall -Werror
```
```bash
gcc -o my-unzip my-unzip.c -Wall -Werror
```
### 4 erilaista ohjelmaa:
#### my-cat
- my-cat.c on ohjelma, joka lukee käyttäjän terminaaliin annetun tiedoston ja tulostaa sen terminaaliin. Ohjelma pystyy käsittelemään joko yhden tai useamman tiedoston, mutta jos annetaan 0 ei tulosta mitään.
  Jos tiedosto on väärä tai sitä ei voida avata tulostuu virheilmoitus my-cat cannot open file ja sen jälkeen ohjelma palauttaa 1.
#### my-grep
- my-grep.c ohjelma etsii käyttäjän antamaa sanaa tiedostosta, mutta sanan täytyy olla täysin sama ja jos kirjoitetaan isolla ja tiedostossa pienellä sitä ei tulosteta.
  Rivit luetaan yksi kerrallaan ja jos rivissä on sana mitä etsitään, se tulostetaan ja muita rivejä ei tulosteta. Ohjelma voidaan suorittaa standardisyötteellä, mutta myös tiedostolla.
  Jos ei anneta argumenttia, tulostuu virheilmoitus my-grep: searchterm [file ...]. 

#### my-zip
- my-zip.c on ohjelma, joka pakkaa tiedostot käyttäen RLE-menetelmää. Ohjelmalla pystytään pakkaamaan 1 tai useampi tiedosto. Ohjelma lukee merkit yksi kerrallaan ja pakkaa ne. Jos ei anneta tiedostoa, tulostuu virheilmoitus my-zip: file1 [file2 ...]. Tiedostojen pakattu tuloste on binäärimuodossa ja tulostetaan stdout.
  
#### my-unzip
- my-unzip.c on ohjelma, joka purkaa tiedostot, jotka on pakattu RLE-menetelmällä my-zip ohjelmassa. Ohjelmalla voidaan purkaa joko yksi tai useita tiedostoja kerralla. Tulostetaan stdout. Jos tiedostoa ei anneta, tulostetaan virheilmoitus my-unzip: file1 [file2 ...] ja palauttaa 1. Tiedoston purkamisen jälkeen siitä tulee pakkaamaton yhtenäinen tekstirivi. 

## Ohjelmien käyttö (esimerkki tiedostonimet)
```bash
./my-cat input.txt
```
```bash
./my-cat input.txt tiedosto.txt
```
```bash
./my-grep foo bar.txt
```
```bash
./my-grep foo bar.txt tiedosto.txt
```
```bash
./my-grep foo
```
```bash
./my-zip input.txt > zip.z
```
```bash
./my-zip input.txt input2.txt > zip.z
```
```bash
./my-unzip zip.z
```
