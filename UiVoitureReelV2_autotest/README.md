# UiVoitureReelV2 + tests des composants (15/12)

Ton projet tel qu'il est sur GitHub (commit du 10/12), avec seulement ces changements (marqués « AJOUT 15/12 ») :
- **widgetautotest.h / .cpp** (nouveaux) : une ligne de texte par composant, avec un rond vert (OK) ou rouge (pas OK).
- **mainwindow.ui** : un widget `widgetAutotest` sous les boutons ON/OFF, et une fenêtre de 800 de haut au lieu de 600.
- **mainwindow.h / .cpp** : `WidgetAutotest autotest`, `TCPclient clientAutotest(IP_VOITURE, 1236)` et le connect.
- **UiVoitureReelV2.pro** : les 2 nouveaux fichiers.

Déploie d'abord le nouveau `voiture_reelle` sur le Pi : ton TCPclient attend sans fin le port 1236.
`apercu_sans_materiel.png` : ce que ça donne (testé sur un PC sans la voiture, d'où tout en rouge).
