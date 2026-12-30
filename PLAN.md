# Plan de dezvoltare

[ET: Legacy](https://github.com/etlegacy/etlegacy) și [documentația proiectului](https://etlegacy.readthedocs.io/) sunt repere pentru funcționalități. Nu presupunem compatibilitate cu serverele, modurile sau hărțile existente.

| Etapă | Ce construim | Cum verificăm |
|---|---|---|
| 0.1 | Server dedicat, două echipe, sprint, sărituri cu control în aer, o armă, reapariții în valuri | Doi clienți văd aceeași stare după eliminare și reconectare. Serverul decide loviturile. |
| 0.2 | Macazul 17 din forme simple, genist și medic, reparații și reanimare | Jucăm ambele trasee, testăm blocarea vagonului și victoria la timp. Schimbăm echipele și comparăm timpii. |
| 0.3 | Soldat, specialist în sprijin, cercetaș, muniție, marcaje, hartă tactică, mesaje rapide | Fiecare rol poate ajuta echipa la cel puțin o fază. Marcajele private rămân ascunse adversarilor. |
| 0.4 | Mod cronometru, campanii, experiență, vot, spectator, listă de servere și administrare | Două echipe joacă tur și retur. Verificăm egalitatea și resetarea progresului. |
| 0.5 | Materiale PBR, lumină dinamică opțională, sunet spațial, HUD scalabil, profil competitiv | Comparăm lizibilitatea și timpii de cadru pe NVIDIA, AMD și Intel la 1080p și 1440p. |
| Ulterior | 16 contra 16, boți, instrumente pentru hărți, moduri și reluări | Testăm încărcarea serverului înainte să evaluăm 32 contra 32. |

Windows cu DirectX 12 și Linux cu Vulkan sunt ținte de testare. Publicăm valori FPS doar împreună cu configurația, versiunea driverului, setările și numărul de jucători.
