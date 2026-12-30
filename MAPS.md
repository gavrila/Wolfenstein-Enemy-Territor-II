# Classic map rotation

Only the six maps from the original Wolfenstein: Enemy Territory release are in scope. Community maps, alternate layouts and earlier concept maps are excluded. The development arena is for testing only.

| Campaign | Map | BSP filename |
|---|---|---|
| North Africa | Siwa Oasis | oasis.bsp |
| North Africa | Seawall Battery | battery.bsp |
| North Africa | Gold Rush | goldrush.bsp |
| Central Europe | Würzburg Radar | radar.bsp |
| Central Europe | Rail Gun | railgun.bsp |
| Central Europe | Fuel Dump | fueldump.bsp |

## Gold Rush

First proposed import test. Verify the local BSP header, geometry scale and collision before testing spawn points and objectives. No classic level has been imported into Unreal yet.

## Source files

The supplied pak1.pk3 and pak2.pk3 contain scripts for all six IDs. The latter also contains Last Man Standing scripts. Neither provides BSP geometry. For comparison, see the [ET: Legacy map scripts](https://github.com/etlegacy/etlegacy/tree/master/etmain/maps). Keep original game files and derived assets outside the public repository.
