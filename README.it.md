# Extreme Air Fight Revived

*[Read in English](README.md)*

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)

![Sul mare, nel primo livello](docs/screenshot.png)

**Extreme Air Fight** (Dosch Design, 1998), lo sparatutto arcade con aerei in volo sopra paesaggi 3D filmati, ora funziona su Windows 10 e 11 da una cartella. Il gioco è in inglese.

Il gioco è fatto con il motore ActionPack di FRB Computersysteme: DirectDraw, DirectSound e filmati Cinepak. Questo
progetto gli dà una nuova `ddraw.dll`, che disegna con Direct3D 11 e tiene file e impostazioni nella cartella del
gioco. L'eseguibile del gioco resta invariato; Windows carica la DLL accanto a lui.

## Giocare

1. Scarica `ExtremeAirFight-Revived.zip` dalla pagina [Releases](../../releases) ed estrailo.
2. Avvia `ExtremeAirFight\EAF.EXE`.

Nessuna installazione, nessun CD, nessun diritto di amministratore, e non viene scritto niente nel registro né nella
cartella di Windows. Impostazioni, classifica e log restano nella cartella del gioco.

| Comando | Azione |
| --- | --- |
| Mouse | mira |
| Tasto sinistro | spara |
| Tasto destro | smart bomb |
| Spazio | pausa |
| Esc | salta l'introduzione, torna al menu |
| Alt+Invio | schermo intero o finestra |

START GAME parte dal livello corrente, RESTART sempre dal primo. Le parole per LEVEL-CODE sono `sun`,
`canyon`, `winter`, `white` e `hover`, per i livelli da 1 a 5: scrivine una, poi scegli START GAME.

## Cosa sistema

- **Impostazioni e classifica.** Il gioco le teneva nel registro e nella cartella di Windows, dove un utente normale
  non può scrivere. Ora stanno nella cartella del gioco.
- **Avvio.** Il gioco si copiava nella cartella di Windows e partiva da lì; ora resta dov'è.
- **Schermo intero.** Una finestra senza bordi sopra il monitor, senza cambiare la modalità video. L'immagine mantiene
  le proporzioni 4:3, con pixel nitidi. Può anche andare in una finestra.
- **Filmati al sicuro.** La "turbo mode" del gioco copiava ogni filmato e poi lo cancellava; se la copia non riusciva,
  cancellava l'originale. È sempre spenta.
- **Cambio di finestra.** Mentre un altro programma è in primo piano il gioco aspetta, orologio compreso.
- **Chiusura.** Chiudendo la finestra in un menu, un filmato o un livello, il programma restava acceso senza finestra.
  Ora si chiude.
- **Menu.** Il clic o il tasto che salta l'introduzione non preme più anche un pulsante del menu.

Il disco contiene cinque livelli, anche se i file del gioco ne descrivono dodici.

## Impostazioni

`ExtremeAirFightRevived.ini`, accanto al gioco (aprilo con il Blocco note):

| Sezione | Chiave | Valori (predefinito per primo) | Effetto |
| --- | --- | --- | --- |
| `[display]` | `mode` | `fullscreen`, `window` | fullscreen è una finestra senza bordi sopra il monitor |
| `[display]` | `filter` | `sharp`, `smooth`, `nearest` | pixel nitidi e uguali, più morbido, raddoppio semplice |
| `[display]` | `integer_scale` | `0`, `1` | 1 = solo multipli interi di 640x480 |
| `[display]` | `renderer` | `gpu`, `gdi` | Direct3D 11, oppure GDI se dà problemi |
| `[mouse]` | `capture` | `1`, `0` | a schermo intero il puntatore resta dentro l'immagine |
| `[debug]` | `log` | `1`, `0`, `2` | `ddraw_log.txt`: 1 avvio e problemi, 0 niente, 2 tutto |

La sezione `[game]` contiene le impostazioni del gioco, scritte dalla sua schermata OPTIONS.

## Compilare

Servono Python 3 (con `pillow`, `capstone` e `pefile` solo per gli strumenti di prova e analisi), 7-Zip e Visual
Studio 2022 con C++. Il gioco non è in questo repository: `tools\build.py` legge il CD originale, come immagine `.iso`
o come cartella.

```
pwsh -File tools/make_dist.ps1 -Disc "percorso\di\ExtremeAirFight.iso"
```

Esegue `build.bat` (la DLL) e `tools\build.py` (la cartella del gioco), poi scrive `dist\ExtremeAirFight\` e
`dist\ExtremeAirFight-Revived.zip`. Per lo sviluppo, avvia `build.bat` e poi `python tools\build.py` (con l'immagine in
`iso\`) per creare `game\`; da lì in poi basta `build.bat`, che ci mette anche la nuova DLL.

Il contenuto delle cartelle e i test automatici sono descritti nel [README inglese](README.md); come funzionano il gioco
e il port è in `NOTES.md` (in inglese). Il joystick non è stato provato.

## Licenza

Il codice di questo repository è sotto [licenza MIT](LICENSE). Extreme Air Fight e i suoi dati appartengono ai
rispettivi titolari dei diritti.

## Supporto

Questo progetto è gratuito. Se ti è utile, puoi [offrirmi un caffè su Ko-fi](https://ko-fi.com/xsauroxplayer).
