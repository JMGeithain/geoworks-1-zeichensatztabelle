# Zeichensatz Tabelle für GeoWorks 1

Native 8086-Anwendung für das Ensemble 1.2 Profil des
[PC/GEOS 1 SDK](https://github.com/dnesbitt142/pcgeos-1-sdk-v2). Sie zeigt die
GEOS-Bytewerte `00` bis `FF` als 16×16-Raster. Druckbare Zeichen werden in der
ausgewählten Schrift und vergrößert gezeichnet. In den Rasterzellen erscheinen
keine Hexcodes; der Code des markierten Zeichens steht oben in der Kopfzeile.
Die Tabelle hat einen schmalen Rahmen, und die Zeichen werden etwas kleiner
gezeichnet, damit das Raster ruhiger wirkt.
Kleine Beschriftungen und Informationen verwenden Bison. Der Name der aktiven
Schrift wird größer in dieser Schrift dargestellt; bei Symbol- und LED-Schriften
bleibt der Name zur Lesbarkeit in Berkeley. Der ausgewählte Zeichencode steht
oben neben dem Zeichenfeld. Unter dem Schriftnamen steht der DOS-Dateiname der
zugehörigen `.FNT`-Datei.

## Bedienung

- Zelle mit der Maus oder den Pfeiltasten auswählen.
- Das native Menü **Schrift** in der GeoWorks-Menüleiste enthält die Einträge
  **Berkeley**, **Roman**, **Sans** und **Mono**. Wähle einen Eintrag, um die
  Zeichentabelle mit dieser Schrift neu aufzubauen. **Weitere Schriften...**
  öffnet die scrollbare Schriftenliste mit Vorschau, **Übernehmen** und
  **Schließen**. Die Fontnamen stammen aus der installierten `FONT`- und
  `FONT_EURO`-Dateiliste der hier verwendeten GeoWorks-Installation.
- **K**, **C** oder **Leertaste** kopiert ein druckbares Zeichen in die Zwischenablage.
- Steuerzeichen `00`–`1F` und `7F` sind als Code sichtbar und nicht kopierbar.
- Beim Start ist `A` ausgewählt, damit der Kopierknopf direkt mit einem
  druckbaren Zeichen geprüft werden kann. Der Status zeigt Kopiererfolg oder
  einen Clipboard-Fehler an. `app/g1clip.inc` ist unverändert die
  funktionierende Datei aus GeoZeit: Text- **und** Kopfblock werden per
  `VMAttach` an die Clipboard-Datei gehängt, Eigentümer ist der eigene Prozess,
  Flags `4000h`.
- Das Anwendungsicon stammt aus `icon/icon_zst.pcx` und wird beim Bauen in
  GEOS-Monikergrößen umgewandelt.
- **Datei** enthält Zeichentabelle, Zeichen kopieren und Info.
- **Hilfe ▸ Hilfe zu Zeichensatz Tabelle** öffnet ein echtes GeoWorks-Hilfefenster
  wie in GeoZeit (GenTextDisplay mit Überschriften, Aufzählungen und
  Bildlaufleiste, Knöpfe *Seite hoch*, *Seite runter*, *Schließen*). Der Text
  steht in `tools/help_de.txt` (UTF-8; `H` Überschrift, `T` Text, `B`
  Aufzählung, `C` Fortsetzung, `S` hervorgehoben) und wird beim Bauen von
  `tools/gen_helptext.py` in Text- und Formatläufe umgesetzt.
- Unter dem Raster gibt es zusätzlich echte GEOS-Schaltflächen für **Weitere
  Schriften** und **Zeichen kopieren**. Die Schriftzeile zeigt den Namen der ausgewählten Schrift groß in deren Schrift;
  bei LED- und Symbolfonts bleibt der Name zur Lesbarkeit in Berkeley.
- Die Buildkennung steht nur auf der Info-Seite.
- Das Fenster startet mit einem Inhaltsbereich von 540 × 350 Punkten. Wie bei
  Bounce sind Start-/Mindestgröße und maximale Größe getrennt angegeben; die
  Tabelle kann nur geringfügig bis 540 × 360 Punkte wachsen. In höheren Modi
  startet sie weiterhin in der kleinen Fenstergröße.
- Die Fontliste enthält 105 unterschiedliche Font-IDs aus den bei dieser
  Installation vorhandenen `.FNT`-Dateien. Sie ist ein Snapshot; neue
  Fontdateien erfordern eine Aktualisierung von `app/fontlist.inc`.

Die Zeichentabelle zeigt die Bytewerte des deutschen GeoWorks-1-Zielsystems.
Sie ist keine Unicode-Tabelle.

## Bauen

Voraussetzung ist eine eingerichtete `pcgeos-1-sdk-v2`-Umgebung. Unter Linux
oder WSL:

```sh
SDK=/pfad/zu/pcgeos-1-sdk-v2 ./build.sh
```

Das Ergebnis liegt unter `out/ZGTAB.GEO`. Für Installation GeoWorks sauber
beenden, die Datei nach `GEOWORKS/WORLD` einer Testinstallation kopieren,
GeoWorks neu starten und die App im GeoManager öffnen.

Das Projekt verwendet den SDK-Adapter `ensemble12` (Kernel 622.3, UI 693.0)
und 8086-NASM. `native_runtime_tested` ist gesetzt: Build `20261130-HILFECLIP2`
wurde in GeoWorks 1.28 interaktiv geprüft (Tabelle, Schriften, Kopieren in die
Zwischenablage, Hilfefenster).

