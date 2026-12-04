# GUAITA-FIRMWARE per a Flipper Zero

*Tecnologia lliure. Llengua viva. Coneixement compartit.*
<p align="center">
  <img src="captures/1.png" width="512">
</p>

GUAITA FIRMWARE és una versió modificada i catalanitzada dels firmwares Unleashed i original per a Flipper Zero, amb identitat gràfica pròpia, aplicacions exclusives i elements de la cultura catalana.

El projecte vol normalitzar l’ús del català en la tecnologia i la ciberseguretat, i demostrar que la nostra llengua també té lloc en els dispositius electrònics, els sistemes encastats i el programari lliure.

I sí: algunes il·lustracions de GUAITA inclouen el dofí amb barretina.

## Característiques

- Interfície i textos del sistema traduïts al català, encara en fase de revisió.
- Identitat visual pròpia de GUAITA.
- Gràfics i animacions personalitzats.
- Pantalles de benvinguda i actualització en català.
- Set aplicacions culturals integrades a la categoria **Catalanades**.
- Codi font disponible sota GPL-3.0, amb els avisos i les llicències dels components de tercers.
  <p align="center">
  <img src="captures/2.png" width="512">
</p>

## Catalanades

La categoria **Catalanades** reuneix jocs i aplicacions sobre cultura, tradicions i entreteniment en català.

| Joc o aplicació | Descripció |
|---|---|
| **Enxaneta** | Fes un castell! |
| **Correfoc** | Evita cremar-te! |
| **Fem cagar el Tió** | Segueix els passos i aconsegueix regals. |
| **Sant Jordi** | Cerca una rosa i un llibre per al drac. |
| **El refranyer** | Descobreix refranys populars catalans. |
| **Calendari català** | Edició 2026–2027. |
| **Santoral** | Edició 2026–2027. |

Set petites aplicacions que fan del Flipper Zero un dispositiu una mica més nostre.

## Descàrregues

Les versions publicades es trobaran a [Releases](https://github.com/juliarscat/guaita-firmware/releases).

- **DFU:** imatge completa del firmware, per instal·lar amb qFlipper.
- **TGZ:** paquet d’actualització del firmware.

> **Abans d’instal·lar:** fes una còpia de seguretat de les dades i la configuració del Flipper Zero.

<p align="center">
  <img src="captures/31.png" width="512">
</p>

## Instal·lació

Per instal·lar el fitxer DFU amb qFlipper, connecta el Flipper Zero en mode Recovery i fes servir l’opció **Install from file**. Consulta la [guia oficial de recuperació del firmware](https://docs.flipper.net/zero/basics/firmware-update/firmware-recovery) si necessites instruccions detallades.

El TGZ és el paquet d’actualització. Consulta les instruccions incloses amb la versió publicada abans d’utilitzar-lo.

## Compilació des del codi font

GUAITA és programari lliure. Qualsevol persona pot estudiar-ne el codi, modificar-lo i compilar-lo respectant les llicències corresponents.

Des de Windows, clona el repositori, obre PowerShell a la carpeta del projecte i executa:

```powershell
git clone https://github.com/juliarscat/guaita-firmware.git
cd guaita-firmware
.\build_guaita.cmd
```

L’script utilitza les eines locals incloses al repositori. Els fitxers resultants es generen a `dist\f7-C`:

- Firmware complet: `flipper-z-f7-full-local.dfu`
- Paquet d’actualització: `flipper-z-f7-update-local.tgz`

## Estat del projecte

La traducció es troba en fase de prova i revisió. Encara hi pot haver textos pendents, limitacions tipogràfiques, errors lingüístics o incompatibilitats puntuals.

GUAITA-FIRMWARE és un projecte independent i no està afiliat oficialment a Flipper Devices ni a DarkFlippers.

Les funcions de ciberseguretat i comunicacions radioelèctriques s’han d’utilitzar de manera responsable, en entorns autoritzats i respectant la legislació aplicable.

<p align="center">
  <img src="captures/3.png" width="512">
</p>

## Crèdits i llicències

- **Flipper Devices:** firmware original de Flipper Zero.
- **DarkFlippers:** desenvolupament d’Unleashed.
- **Júlia Rosell Saldaña:** creació de GUAITA-FIRMWARE, localització catalana, identitat gràfica i aplicacions culturals.
- **Sub-GHz Remote:** conserva la llicència MIT i els crèdits de DarkFlippers, @gid9798 i @xMasterX; consulta `applications/main/subghz_remote/LICENSE`.

El firmware es distribueix sota la **GNU General Public License v3.0 (GPL-3.0)**. Es conserven els avisos i les llicències originals dels components i les dependències de tercers.

Projectes de base:

- [Firmware oficial de Flipper Devices](https://github.com/flipperdevices/flipperzero-firmware)
- [Unleashed firmware](https://github.com/DarkFlippers/unleashed-firmware)

## Per què GUAITA?

Perquè el català no ha de ser només una llengua de consum tecnològic, sinó també una llengua de creació, experimentació, desenvolupament i innovació.

Perquè el coneixement compartit ens fa avançar.

I perquè qualsevol dofí cibernètic mereix tenir una barretina.

**GUAITA-FIRMWARE**  
Tecnologia lliure. Llengua viva. Coneixement compartit.

*Ut alii vivant.*

[juliars.cat](https://www.juliars.cat/)

Nota: La documentació tècnica ha estat elaborada i revisada amb l'assistència de Gepi (intel·ligència artificial).
