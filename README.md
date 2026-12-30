# Wolfenstein: Enemy Territor II

Titlu de lucru pentru un FPS independent, neoficial, cu obiective de echipă în al Doilea Război Mondial. Înainte de publicare alegem o marcă originală sau obținem acordul pentru nume.

**Stadiu** — prototip C++ pentru UE 5.5 în curs de dezvoltare. [Compilare și testare](BUILD.md). Nu există încă un executabil. Scriem codul de la zero și creăm geometrie, personaje, interfață, sunete și materiale proprii.

## Primul meci

În [Macazul 17](HARTI.md), atacatorii aleg pe ce linie evacuează un vagon cu echipamente radio. Apărătorii văd schimbarea la semafor și pot muta apărarea. Testăm mai întâi 6 contra 6 pentru a vedea dacă alegerea traseului schimbă efectiv tactica.

[Funcționalități și criterii de testare](PLAN.md) · [Hărți și surse](HARTI.md)

## Platforme pentru Alpha 0.1

Prioritatea este serverul dedicat pe ambele sisteme. Planificăm patru pachete separate.

| Sistem | Client de joc | Server dedicat |
|---|---|---|
| Linux | Vulkan | Fără interfață grafică, administrabil prin terminal |
| Windows | DirectX 12 | Fără interfață grafică, administrabil prin PowerShell |

Jucătorii de pe ambele platforme vor putea participa la același meci indiferent de sistemul gazdei. Vezi [testele de compatibilitate propuse](PLAN.md#servere-dedicate).
