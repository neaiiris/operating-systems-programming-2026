## Projekti 3: Unix Shell

### Kuvaus

Projektissa toteutettiin C-kielellä Unix Shell `wish`.

Ohjelma toimii interaktiivisessa tilassa ja batch-tilassa.

Ohjelmassa on ominaisuudet:
- Perustoiminnot (Basic shell)
- Tulosteen uudelleenohjaus (Redirection)
- Rinnakkaiset komennot (Parallel commands)
- Hakupolkujen käsittely (Path handling)
- Sisäänrakennetut komennot (`exit`, `cd`, `path`)
- Virheilmoitukset

### Kääntäminen

Ohjelma käännetään komennolla:

```bash
gcc -o wish wish.c -Wall -Werror
```
TAI
```bash
make
```
### Ohjelman käyttö

**Interaktiivinen tila:**

- Käynnistys:

  ```bash
  ./wish
  ```

- Sulkeminen:

  ```bash
  exit
  ```

**Batch-tila:**

- Käynnistys:

  ```bash
  ./wish batch.txt
  ```
