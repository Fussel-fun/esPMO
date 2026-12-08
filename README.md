Das ist Ein Handheld Projekt aus dem ESP 32 Micro Controller

Im Projekt Sind Library's Für Das Programmieren Eines 5110 LCD Displays 2 Button als Input Ein Python Bild To ASCII Converter
so wie Funktionen für Text Und Bild Darstellung auf Dem Display Und PCB File Um alles auf einem Simlpen PCB Zu Verbinden.

PARTS:
2x 12mm Button 
1x 5110 LCD (Nokia Screen)
1x ESP 32 Wroom (DOIT Dev Kit v1)
1x 330 Ohm Resistor 
Alles Zu Löten oder PrototypBoard und Jumper Wire 

PIN OUT:

Button One (Right)

Button Two (Left)

LCD 5110

LIBS:
espguiedit.h
Pre Designed Main Menu und Spiele 

espio.h
Lib für Input Knöpfe lesen Etc.

espmo.h
Animation von BMO Für Sleep und Boot 

espstorelib.h
Gibt Funktion Um Daten in Files Zu Speichern

lcd5110lib.h
Gibt Funktion Um Display Zu starten Und Zu Updaten

printing.h
Gibt Funktion Für Text Und Bild Print auf LCD Print.
Um Mehr Bilder und Grafiken Hinzu zu fügen Füge das In ASCII Bild vom Converter Text File in den C file der lib und linke es im .h file 


How To Flash:
Bis jetzt ist Der beste Weg Über VS Code Mit PlatformIO selbst zu Flash.
Das Gibt Auch Die Möglichkeit Den source Code zu Editieren/Ergänzen 

Schritt 1:
Die Repo Files Runter zu laden oder per CLI zu klonen mit:

git clone https://github.com/Fussel-fun/esPMO

und die PlatformIO Erweiterung installieren 

Schritt 2: 
in VSCode Auf PlatformIO gehen und dann auf Open Klicken.
Im Geöffnetem Fenster Auf Open Project gehen und Github-Repo Ordner auswählen 

Schritt 3:
Passen an und ändere was du willst oder ändere nichts Für die Demo Version und klicke ganz unten auf den Pfeil nach Rechts ->

Schritt 4: 
HAVE FUN !! 
(Oder Erweitere Das Projekt mit dem Offenen GPIOs)

** THIS PART IS FOR ME ONLY IF YOU READ THIS STOP!! ITS A PRIVATE REPO ANYWAY SO WHY AND HOW ARE YOU READING THIS ANYHOW?! HUH **

TODO:

Program Rudi Menu on Button 2:

-Hunger

Wenn Hunger Voll Darf Nicht Gespielt Werden 

Wenn Gespielt Wird Dann Hunger Und Fun Steigt um 3

wenn Food Given Hunger Geht down 6

-Fun

Wenn Hunger unter 10 und Fun Voll dann Freundschaft Steigt 

-Freundschaft 

Wenn Freundschaft für 3 min Steigt Dann Freunschafts Level steigt um 1 



Program Random Boot Messages:

Personalized Für Jede Person (Fee, Dome, Opa, Mum Dad)

Funny


Solder PCB After Everything Arrived:

ESPs Da 

Button Da

resistor Da

PCB

LCD

Record Making Video: 

-Explain Lib

-Solder PCBs

-Flash Chips 

-Make New QR Code Last Menu point



