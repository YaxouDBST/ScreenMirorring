# AirPlay Receiver (PC comme Apple TV)

Ce projet transforme ton PC Linux en recepteur AirPlay visible sur iPhone/iPad pour la recopie d'ecran.

## Prerequis

- Linux (Ubuntu/Debian)
- iPhone/iPad et PC sur le meme reseau Wi-Fi

## Installation

```bash
cd ~/Documents/ScreenMirorring
bash install_airplay.sh
```

## Lancement

```bash
cd ~/Documents/ScreenMirorring
bash run_airplay.sh
```

Nom par defaut visible sur iOS: `Apple TV Yaxou`

Tu peux changer le nom:

```bash
bash run_airplay.sh "Salon TV"
```

## Sur iPhone/iPad

1. Ouvre le Centre de controle
2. Appuie sur `Recopie de l'ecran`
3. Choisis le nom du recepteur (ex: `Apple TV Yaxou`)

## Notes

- Ce setup fait uniquement la recopie video (pas de controle tactile).
- Si le recepteur n'apparait pas: verifie que PC + iPhone sont sur le meme reseau et que `avahi-daemon` tourne.

## Controle tactile depuis le PC (WDA)

AirPlay seul est uniquement video. Pour controler l'iPhone depuis le PC, ce projet ajoute un canal de controle WebDriverAgent via `pymobiledevice3`.

Prerequis controle:

- iPhone connecte en USB et autorise (Trust)
- Developer Mode active sur l'iPhone
- image developpeur montee (`pymobiledevice3 mounter auto-mount`)

1. Dans un terminal, lance le tunnel iOS 17+:

```bash
cd ~/Documents/ScreenMirorring
bash start_ios_tunnel.sh
```

2. Dans un autre terminal, envoie des actions tactiles:

```bash
cd ~/Documents/ScreenMirorring
bash ios_touch.sh status
bash ios_touch.sh unlock
bash ios_touch.sh press home
bash ios_touch.sh swipe 300 1000 300 300
bash ios_touch.sh tap "General" name com.apple.Preferences
```

3. En parallele, tu peux garder le mirroring AirPlay:

```bash
bash run_airplay.sh "Apple TV Yaxou"
```

## Diagnostic rapide

```bash
systemctl status avahi-daemon
~/.local/bin/uxplay -h
```
