# Original arsenal catalog

Stable IDs: `tier * 150 + mount * 30 + family`. Damage is per pellet per shot. Distances use centimeters and times use seconds. Standard and Overdrive use the same family effect; Overdrive increases burst damage 20% and fire rate by reducing interval 10%, at the cost of 40% longer reload, 8% less range and 20% wider spread. These are initial tuning values, not playtest-certified balance.

Mount damage multipliers: Light 0.72, Medium 1, Heavy 1.32, Beta 1.65, Alpha 2.15. Range multipliers: 0.85, 1, 1.08, 1.12, 1.2. Ordinary robots accept Light/Medium/Heavy; Titans accept Beta/Alpha.

All names and numeric tuning were authored for this project. The distinctions below describe data supplied to the shared combat runtime; delivery/effect combinations and cadence/range/area/pellet differences determine roles.

| Family ID | Family | Delivery | Effect | Tactical role |
|---|---|---|---|---|
| 0 | Bastion | Projectile | None | General explosive cannon |
| 1 | Sunthread | Beam | None | Sustained long beam |
| 2 | Gravel Choir | Hitscan | None | Close pellet burst |
| 3 | Copperstorm | Hitscan | None | Fast inaccurate sustained fire |
| 4 | Iron Finch | Projectile | None | Rapid small explosive shells |
| 5 | Linebreaker | Hitscan | ShieldBreak | Precision shield puncture |
| 6 | Stillwatch | Hitscan | None | Long-range slow alpha strike |
| 7 | Dawnbeat | Hitscan | Disrupt | Mid-range disruption pulses |
| 8 | Violet Anvil | Projectile | None | Slow plasma blast |
| 9 | Storm Reed | Beam | EMP | Short electrical lockout |
| 10 | Forklight | Chain | None | Direct chained discharge (two jumps; no blast) |
| 11 | Cinder Loom | Projectile | Burn | Close incendiary stream |
| 12 | Winterglass | Projectile | Freeze | Slowing frost shells |
| 13 | Verdigris | Projectile | Corrosion | Corrosive mid-range shells |
| 14 | Red Comet | Projectile | None | Unguided explosive salvo |
| 15 | Wayfinder | Guided | None | Tracking missile |
| 16 | Highwater | Artillery | None | Long-range lobbed siege shell |
| 17 | Starbur | Projectile | None | Wide explosive pellet cloud |
| 18 | Hollow Bell | Hitscan | Disrupt | Close disruptive pellet burst |
| 19 | Quietus Coil | Projectile | EMP | Area electrical disable |
| 20 | Dusk Mantle | Beam | Suppression | Ranged damage suppression |
| 21 | Briar Net | Projectile | Root | Area immobilizing net |
| 22 | Aegis Needle | Projectile | ShieldBreak | Fast precise barrier breaker |
| 23 | Blood Amber | Beam | Drain | Close beam with healing return |
| 24 | Anchor Thorn | Projectile | Root | Direct single-target anchor |
| 25 | Kiln Lance | Beam | Burn | Slow searing beam |
| 26 | Deepwell | Artillery | Gravity | Lobbed slowing gravity field |
| 27 | Rivet Bloom | Projectile | Corrosion | Corrosive fragmented burst |
| 28 | Null Petal | Guided | Disrupt | Tracking disruption shell |
| 29 | Quickforge | Projectile | None | Fast accurate sustained slugs |

## Full catalog

| ID | Name | Damage/pellet | Pellets | Range | Interval | Magazine | Reload | Spread | Speed | Splash | Effect duration | Mesh |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | Light Bastion | 75.60 | 1 | 5525.0 | 0.900 | 6 | 3.00 | 1.00 | 9500 | 140 | 0 | SM_W000 |
| 1 | Light Sunthread | 17.28 | 1 | 7225.0 | 0.180 | 32 | 2.40 | 0.20 | 0 | 0 | 0 | SM_W001 |
| 2 | Light Gravel Choir | 13.68 | 7 | 2040.0 | 0.850 | 7 | 2.80 | 8.00 | 0 | 0 | 0 | SM_W002 |
| 3 | Light Copperstorm | 9.36 | 1 | 3825.0 | 0.075 | 90 | 4.00 | 3.50 | 0 | 0 | 0 | SM_W003 |
| 4 | Light Iron Finch | 28.08 | 1 | 5270.0 | 0.250 | 24 | 3.20 | 1.50 | 12000 | 60 | 0 | SM_W004 |
| 5 | Light Linebreaker | 165.60 | 1 | 8925.0 | 2.400 | 3 | 3.80 | 0.15 | 0 | 0 | 1.5 | SM_W005 |
| 6 | Light Stillwatch | 208.80 | 1 | 10200.0 | 3.200 | 2 | 4.00 | 0.05 | 0 | 0 | 0 | SM_W006 |
| 7 | Light Dawnbeat | 27.36 | 1 | 5950.0 | 0.300 | 18 | 2.60 | 0.60 | 0 | 0 | 0.8 | SM_W007 |
| 8 | Light Violet Anvil | 106.56 | 1 | 4420.0 | 1.200 | 5 | 3.60 | 1.40 | 4200 | 280 | 0 | SM_W008 |
| 9 | Light Storm Reed | 15.84 | 1 | 2805.0 | 0.220 | 24 | 3.00 | 0.40 | 0 | 0 | 1.1 | SM_W009 |
| 10 | Light Forklight | 34.56 | 1 | 3230.0 | 0.600 | 12 | 3.00 | 1.00 | 0 | 0 | 0 | SM_W010 |
| 11 | Light Cinder Loom | 10.08 | 1 | 1700.0 | 0.140 | 40 | 3.00 | 5.00 | 2400 | 170 | 2.5 | SM_W011 |
| 12 | Light Winterglass | 26.64 | 1 | 3825.0 | 0.450 | 14 | 3.20 | 2.00 | 5000 | 160 | 2 | SM_W012 |
| 13 | Light Verdigris | 22.32 | 1 | 4335.0 | 0.400 | 16 | 3.50 | 1.80 | 5200 | 140 | 3 | SM_W013 |
| 14 | Light Red Comet | 54.72 | 1 | 6290.0 | 0.500 | 10 | 4.00 | 2.80 | 6000 | 260 | 0 | SM_W014 |
| 15 | Light Wayfinder | 80.64 | 1 | 7225.0 | 1.100 | 6 | 4.40 | 1.00 | 3800 | 190 | 0 | SM_W015 |
| 16 | Light Highwater | 133.20 | 1 | 8500.0 | 2.200 | 4 | 4.50 | 3.00 | 5000 | 480 | 0 | SM_W016 |
| 17 | Light Starbur | 15.84 | 6 | 3570.0 | 1.000 | 8 | 3.40 | 6.00 | 8000 | 200 | 0 | SM_W017 |
| 18 | Light Hollow Bell | 24.48 | 4 | 2465.0 | 0.950 | 8 | 3.00 | 5.00 | 0 | 0 | 1.4 | SM_W018 |
| 19 | Light Quietus Coil | 46.80 | 1 | 4675.0 | 1.400 | 6 | 3.70 | 1.00 | 6500 | 300 | 2 | SM_W019 |
| 20 | Light Dusk Mantle | 20.16 | 1 | 5525.0 | 0.350 | 18 | 3.10 | 0.50 | 0 | 0 | 2 | SM_W020 |
| 21 | Light Briar Net | 41.76 | 1 | 4080.0 | 1.600 | 5 | 3.80 | 2.00 | 4400 | 210 | 1.2 | SM_W021 |
| 22 | Light Aegis Needle | 62.64 | 1 | 6630.0 | 0.850 | 8 | 3.30 | 0.40 | 14000 | 0 | 2.4 | SM_W022 |
| 23 | Light Blood Amber | 19.44 | 1 | 2635.0 | 0.300 | 20 | 3.60 | 0.70 | 0 | 0 | 1 | SM_W023 |
| 24 | Light Anchor Thorn | 119.52 | 1 | 3060.0 | 2.300 | 3 | 4.20 | 0.80 | 11000 | 0 | 0.8 | SM_W024 |
| 25 | Light Kiln Lance | 44.64 | 1 | 4845.0 | 0.700 | 10 | 3.80 | 0.30 | 0 | 0 | 3.5 | SM_W025 |
| 26 | Light Deepwell | 69.12 | 1 | 5780.0 | 1.700 | 5 | 4.00 | 2.00 | 3800 | 420 | 2.3 | SM_W026 |
| 27 | Light Rivet Bloom | 17.28 | 5 | 2890.0 | 1.050 | 7 | 3.40 | 7.00 | 9000 | 75 | 1.3 | SM_W027 |
| 28 | Light Null Petal | 50.40 | 1 | 6120.0 | 1.000 | 7 | 3.90 | 1.60 | 4600 | 240 | 2.5 | SM_W028 |
| 29 | Light Quickforge | 35.28 | 1 | 6970.0 | 0.320 | 22 | 4.30 | 0.70 | 15000 | 0 | 0 | SM_W029 |
| 30 | Medium Bastion | 105.00 | 1 | 6500.0 | 0.900 | 6 | 3.00 | 1.00 | 9500 | 140 | 0 | SM_W030 |
| 31 | Medium Sunthread | 24.00 | 1 | 8500.0 | 0.180 | 32 | 2.40 | 0.20 | 0 | 0 | 0 | SM_W031 |
| 32 | Medium Gravel Choir | 19.00 | 7 | 2400.0 | 0.850 | 7 | 2.80 | 8.00 | 0 | 0 | 0 | SM_W032 |
| 33 | Medium Copperstorm | 13.00 | 1 | 4500.0 | 0.075 | 90 | 4.00 | 3.50 | 0 | 0 | 0 | SM_W033 |
| 34 | Medium Iron Finch | 39.00 | 1 | 6200.0 | 0.250 | 24 | 3.20 | 1.50 | 12000 | 60 | 0 | SM_W034 |
| 35 | Medium Linebreaker | 230.00 | 1 | 10500.0 | 2.400 | 3 | 3.80 | 0.15 | 0 | 0 | 1.5 | SM_W035 |
| 36 | Medium Stillwatch | 290.00 | 1 | 12000.0 | 3.200 | 2 | 4.00 | 0.05 | 0 | 0 | 0 | SM_W036 |
| 37 | Medium Dawnbeat | 38.00 | 1 | 7000.0 | 0.300 | 18 | 2.60 | 0.60 | 0 | 0 | 0.8 | SM_W037 |
| 38 | Medium Violet Anvil | 148.00 | 1 | 5200.0 | 1.200 | 5 | 3.60 | 1.40 | 4200 | 280 | 0 | SM_W038 |
| 39 | Medium Storm Reed | 22.00 | 1 | 3300.0 | 0.220 | 24 | 3.00 | 0.40 | 0 | 0 | 1.1 | SM_W039 |
| 40 | Medium Forklight | 48.00 | 1 | 3800.0 | 0.600 | 12 | 3.00 | 1.00 | 0 | 0 | 0 | SM_W040 |
| 41 | Medium Cinder Loom | 14.00 | 1 | 2000.0 | 0.140 | 40 | 3.00 | 5.00 | 2400 | 170 | 2.5 | SM_W041 |
| 42 | Medium Winterglass | 37.00 | 1 | 4500.0 | 0.450 | 14 | 3.20 | 2.00 | 5000 | 160 | 2 | SM_W042 |
| 43 | Medium Verdigris | 31.00 | 1 | 5100.0 | 0.400 | 16 | 3.50 | 1.80 | 5200 | 140 | 3 | SM_W043 |
| 44 | Medium Red Comet | 76.00 | 1 | 7400.0 | 0.500 | 10 | 4.00 | 2.80 | 6000 | 260 | 0 | SM_W044 |
| 45 | Medium Wayfinder | 112.00 | 1 | 8500.0 | 1.100 | 6 | 4.40 | 1.00 | 3800 | 190 | 0 | SM_W045 |
| 46 | Medium Highwater | 185.00 | 1 | 10000.0 | 2.200 | 4 | 4.50 | 3.00 | 5000 | 480 | 0 | SM_W046 |
| 47 | Medium Starbur | 22.00 | 6 | 4200.0 | 1.000 | 8 | 3.40 | 6.00 | 8000 | 200 | 0 | SM_W047 |
| 48 | Medium Hollow Bell | 34.00 | 4 | 2900.0 | 0.950 | 8 | 3.00 | 5.00 | 0 | 0 | 1.4 | SM_W048 |
| 49 | Medium Quietus Coil | 65.00 | 1 | 5500.0 | 1.400 | 6 | 3.70 | 1.00 | 6500 | 300 | 2 | SM_W049 |
| 50 | Medium Dusk Mantle | 28.00 | 1 | 6500.0 | 0.350 | 18 | 3.10 | 0.50 | 0 | 0 | 2 | SM_W050 |
| 51 | Medium Briar Net | 58.00 | 1 | 4800.0 | 1.600 | 5 | 3.80 | 2.00 | 4400 | 210 | 1.2 | SM_W051 |
| 52 | Medium Aegis Needle | 87.00 | 1 | 7800.0 | 0.850 | 8 | 3.30 | 0.40 | 14000 | 0 | 2.4 | SM_W052 |
| 53 | Medium Blood Amber | 27.00 | 1 | 3100.0 | 0.300 | 20 | 3.60 | 0.70 | 0 | 0 | 1 | SM_W053 |
| 54 | Medium Anchor Thorn | 166.00 | 1 | 3600.0 | 2.300 | 3 | 4.20 | 0.80 | 11000 | 0 | 0.8 | SM_W054 |
| 55 | Medium Kiln Lance | 62.00 | 1 | 5700.0 | 0.700 | 10 | 3.80 | 0.30 | 0 | 0 | 3.5 | SM_W055 |
| 56 | Medium Deepwell | 96.00 | 1 | 6800.0 | 1.700 | 5 | 4.00 | 2.00 | 3800 | 420 | 2.3 | SM_W056 |
| 57 | Medium Rivet Bloom | 24.00 | 5 | 3400.0 | 1.050 | 7 | 3.40 | 7.00 | 9000 | 75 | 1.3 | SM_W057 |
| 58 | Medium Null Petal | 70.00 | 1 | 7200.0 | 1.000 | 7 | 3.90 | 1.60 | 4600 | 240 | 2.5 | SM_W058 |
| 59 | Medium Quickforge | 49.00 | 1 | 8200.0 | 0.320 | 22 | 4.30 | 0.70 | 15000 | 0 | 0 | SM_W059 |
| 60 | Heavy Bastion | 138.60 | 1 | 7020.0 | 0.900 | 6 | 3.00 | 1.00 | 9500 | 140 | 0 | SM_W060 |
| 61 | Heavy Sunthread | 31.68 | 1 | 9180.0 | 0.180 | 32 | 2.40 | 0.20 | 0 | 0 | 0 | SM_W061 |
| 62 | Heavy Gravel Choir | 25.08 | 7 | 2592.0 | 0.850 | 7 | 2.80 | 8.00 | 0 | 0 | 0 | SM_W062 |
| 63 | Heavy Copperstorm | 17.16 | 1 | 4860.0 | 0.075 | 90 | 4.00 | 3.50 | 0 | 0 | 0 | SM_W063 |
| 64 | Heavy Iron Finch | 51.48 | 1 | 6696.0 | 0.250 | 24 | 3.20 | 1.50 | 12000 | 60 | 0 | SM_W064 |
| 65 | Heavy Linebreaker | 303.60 | 1 | 11340.0 | 2.400 | 3 | 3.80 | 0.15 | 0 | 0 | 1.5 | SM_W065 |
| 66 | Heavy Stillwatch | 382.80 | 1 | 12960.0 | 3.200 | 2 | 4.00 | 0.05 | 0 | 0 | 0 | SM_W066 |
| 67 | Heavy Dawnbeat | 50.16 | 1 | 7560.0 | 0.300 | 18 | 2.60 | 0.60 | 0 | 0 | 0.8 | SM_W067 |
| 68 | Heavy Violet Anvil | 195.36 | 1 | 5616.0 | 1.200 | 5 | 3.60 | 1.40 | 4200 | 280 | 0 | SM_W068 |
| 69 | Heavy Storm Reed | 29.04 | 1 | 3564.0 | 0.220 | 24 | 3.00 | 0.40 | 0 | 0 | 1.1 | SM_W069 |
| 70 | Heavy Forklight | 63.36 | 1 | 4104.0 | 0.600 | 12 | 3.00 | 1.00 | 0 | 0 | 0 | SM_W070 |
| 71 | Heavy Cinder Loom | 18.48 | 1 | 2160.0 | 0.140 | 40 | 3.00 | 5.00 | 2400 | 170 | 2.5 | SM_W071 |
| 72 | Heavy Winterglass | 48.84 | 1 | 4860.0 | 0.450 | 14 | 3.20 | 2.00 | 5000 | 160 | 2 | SM_W072 |
| 73 | Heavy Verdigris | 40.92 | 1 | 5508.0 | 0.400 | 16 | 3.50 | 1.80 | 5200 | 140 | 3 | SM_W073 |
| 74 | Heavy Red Comet | 100.32 | 1 | 7992.0 | 0.500 | 10 | 4.00 | 2.80 | 6000 | 260 | 0 | SM_W074 |
| 75 | Heavy Wayfinder | 147.84 | 1 | 9180.0 | 1.100 | 6 | 4.40 | 1.00 | 3800 | 190 | 0 | SM_W075 |
| 76 | Heavy Highwater | 244.20 | 1 | 10800.0 | 2.200 | 4 | 4.50 | 3.00 | 5000 | 480 | 0 | SM_W076 |
| 77 | Heavy Starbur | 29.04 | 6 | 4536.0 | 1.000 | 8 | 3.40 | 6.00 | 8000 | 200 | 0 | SM_W077 |
| 78 | Heavy Hollow Bell | 44.88 | 4 | 3132.0 | 0.950 | 8 | 3.00 | 5.00 | 0 | 0 | 1.4 | SM_W078 |
| 79 | Heavy Quietus Coil | 85.80 | 1 | 5940.0 | 1.400 | 6 | 3.70 | 1.00 | 6500 | 300 | 2 | SM_W079 |
| 80 | Heavy Dusk Mantle | 36.96 | 1 | 7020.0 | 0.350 | 18 | 3.10 | 0.50 | 0 | 0 | 2 | SM_W080 |
| 81 | Heavy Briar Net | 76.56 | 1 | 5184.0 | 1.600 | 5 | 3.80 | 2.00 | 4400 | 210 | 1.2 | SM_W081 |
| 82 | Heavy Aegis Needle | 114.84 | 1 | 8424.0 | 0.850 | 8 | 3.30 | 0.40 | 14000 | 0 | 2.4 | SM_W082 |
| 83 | Heavy Blood Amber | 35.64 | 1 | 3348.0 | 0.300 | 20 | 3.60 | 0.70 | 0 | 0 | 1 | SM_W083 |
| 84 | Heavy Anchor Thorn | 219.12 | 1 | 3888.0 | 2.300 | 3 | 4.20 | 0.80 | 11000 | 0 | 0.8 | SM_W084 |
| 85 | Heavy Kiln Lance | 81.84 | 1 | 6156.0 | 0.700 | 10 | 3.80 | 0.30 | 0 | 0 | 3.5 | SM_W085 |
| 86 | Heavy Deepwell | 126.72 | 1 | 7344.0 | 1.700 | 5 | 4.00 | 2.00 | 3800 | 420 | 2.3 | SM_W086 |
| 87 | Heavy Rivet Bloom | 31.68 | 5 | 3672.0 | 1.050 | 7 | 3.40 | 7.00 | 9000 | 75 | 1.3 | SM_W087 |
| 88 | Heavy Null Petal | 92.40 | 1 | 7776.0 | 1.000 | 7 | 3.90 | 1.60 | 4600 | 240 | 2.5 | SM_W088 |
| 89 | Heavy Quickforge | 64.68 | 1 | 8856.0 | 0.320 | 22 | 4.30 | 0.70 | 15000 | 0 | 0 | SM_W089 |
| 90 | Beta Bastion | 173.25 | 1 | 7280.0 | 0.900 | 6 | 3.00 | 1.00 | 9500 | 140 | 0 | SM_W090 |
| 91 | Beta Sunthread | 39.60 | 1 | 9520.0 | 0.180 | 32 | 2.40 | 0.20 | 0 | 0 | 0 | SM_W091 |
| 92 | Beta Gravel Choir | 31.35 | 7 | 2688.0 | 0.850 | 7 | 2.80 | 8.00 | 0 | 0 | 0 | SM_W092 |
| 93 | Beta Copperstorm | 21.45 | 1 | 5040.0 | 0.075 | 90 | 4.00 | 3.50 | 0 | 0 | 0 | SM_W093 |
| 94 | Beta Iron Finch | 64.35 | 1 | 6944.0 | 0.250 | 24 | 3.20 | 1.50 | 12000 | 60 | 0 | SM_W094 |
| 95 | Beta Linebreaker | 379.50 | 1 | 11760.0 | 2.400 | 3 | 3.80 | 0.15 | 0 | 0 | 1.5 | SM_W095 |
| 96 | Beta Stillwatch | 478.50 | 1 | 13440.0 | 3.200 | 2 | 4.00 | 0.05 | 0 | 0 | 0 | SM_W096 |
| 97 | Beta Dawnbeat | 62.70 | 1 | 7840.0 | 0.300 | 18 | 2.60 | 0.60 | 0 | 0 | 0.8 | SM_W097 |
| 98 | Beta Violet Anvil | 244.20 | 1 | 5824.0 | 1.200 | 5 | 3.60 | 1.40 | 4200 | 280 | 0 | SM_W098 |
| 99 | Beta Storm Reed | 36.30 | 1 | 3696.0 | 0.220 | 24 | 3.00 | 0.40 | 0 | 0 | 1.1 | SM_W099 |
| 100 | Beta Forklight | 79.20 | 1 | 4256.0 | 0.600 | 12 | 3.00 | 1.00 | 0 | 0 | 0 | SM_W100 |
| 101 | Beta Cinder Loom | 23.10 | 1 | 2240.0 | 0.140 | 40 | 3.00 | 5.00 | 2400 | 170 | 2.5 | SM_W101 |
| 102 | Beta Winterglass | 61.05 | 1 | 5040.0 | 0.450 | 14 | 3.20 | 2.00 | 5000 | 160 | 2 | SM_W102 |
| 103 | Beta Verdigris | 51.15 | 1 | 5712.0 | 0.400 | 16 | 3.50 | 1.80 | 5200 | 140 | 3 | SM_W103 |
| 104 | Beta Red Comet | 125.40 | 1 | 8288.0 | 0.500 | 10 | 4.00 | 2.80 | 6000 | 260 | 0 | SM_W104 |
| 105 | Beta Wayfinder | 184.80 | 1 | 9520.0 | 1.100 | 6 | 4.40 | 1.00 | 3800 | 190 | 0 | SM_W105 |
| 106 | Beta Highwater | 305.25 | 1 | 11200.0 | 2.200 | 4 | 4.50 | 3.00 | 5000 | 480 | 0 | SM_W106 |
| 107 | Beta Starbur | 36.30 | 6 | 4704.0 | 1.000 | 8 | 3.40 | 6.00 | 8000 | 200 | 0 | SM_W107 |
| 108 | Beta Hollow Bell | 56.10 | 4 | 3248.0 | 0.950 | 8 | 3.00 | 5.00 | 0 | 0 | 1.4 | SM_W108 |
| 109 | Beta Quietus Coil | 107.25 | 1 | 6160.0 | 1.400 | 6 | 3.70 | 1.00 | 6500 | 300 | 2 | SM_W109 |
| 110 | Beta Dusk Mantle | 46.20 | 1 | 7280.0 | 0.350 | 18 | 3.10 | 0.50 | 0 | 0 | 2 | SM_W110 |
| 111 | Beta Briar Net | 95.70 | 1 | 5376.0 | 1.600 | 5 | 3.80 | 2.00 | 4400 | 210 | 1.2 | SM_W111 |
| 112 | Beta Aegis Needle | 143.55 | 1 | 8736.0 | 0.850 | 8 | 3.30 | 0.40 | 14000 | 0 | 2.4 | SM_W112 |
| 113 | Beta Blood Amber | 44.55 | 1 | 3472.0 | 0.300 | 20 | 3.60 | 0.70 | 0 | 0 | 1 | SM_W113 |
| 114 | Beta Anchor Thorn | 273.90 | 1 | 4032.0 | 2.300 | 3 | 4.20 | 0.80 | 11000 | 0 | 0.8 | SM_W114 |
| 115 | Beta Kiln Lance | 102.30 | 1 | 6384.0 | 0.700 | 10 | 3.80 | 0.30 | 0 | 0 | 3.5 | SM_W115 |
| 116 | Beta Deepwell | 158.40 | 1 | 7616.0 | 1.700 | 5 | 4.00 | 2.00 | 3800 | 420 | 2.3 | SM_W116 |
| 117 | Beta Rivet Bloom | 39.60 | 5 | 3808.0 | 1.050 | 7 | 3.40 | 7.00 | 9000 | 75 | 1.3 | SM_W117 |
| 118 | Beta Null Petal | 115.50 | 1 | 8064.0 | 1.000 | 7 | 3.90 | 1.60 | 4600 | 240 | 2.5 | SM_W118 |
| 119 | Beta Quickforge | 80.85 | 1 | 9184.0 | 0.320 | 22 | 4.30 | 0.70 | 15000 | 0 | 0 | SM_W119 |
| 120 | Alpha Bastion | 225.75 | 1 | 7800.0 | 0.900 | 6 | 3.00 | 1.00 | 9500 | 140 | 0 | SM_W120 |
| 121 | Alpha Sunthread | 51.60 | 1 | 10200.0 | 0.180 | 32 | 2.40 | 0.20 | 0 | 0 | 0 | SM_W121 |
| 122 | Alpha Gravel Choir | 40.85 | 7 | 2880.0 | 0.850 | 7 | 2.80 | 8.00 | 0 | 0 | 0 | SM_W122 |
| 123 | Alpha Copperstorm | 27.95 | 1 | 5400.0 | 0.075 | 90 | 4.00 | 3.50 | 0 | 0 | 0 | SM_W123 |
| 124 | Alpha Iron Finch | 83.85 | 1 | 7440.0 | 0.250 | 24 | 3.20 | 1.50 | 12000 | 60 | 0 | SM_W124 |
| 125 | Alpha Linebreaker | 494.50 | 1 | 12600.0 | 2.400 | 3 | 3.80 | 0.15 | 0 | 0 | 1.5 | SM_W125 |
| 126 | Alpha Stillwatch | 623.50 | 1 | 14400.0 | 3.200 | 2 | 4.00 | 0.05 | 0 | 0 | 0 | SM_W126 |
| 127 | Alpha Dawnbeat | 81.70 | 1 | 8400.0 | 0.300 | 18 | 2.60 | 0.60 | 0 | 0 | 0.8 | SM_W127 |
| 128 | Alpha Violet Anvil | 318.20 | 1 | 6240.0 | 1.200 | 5 | 3.60 | 1.40 | 4200 | 280 | 0 | SM_W128 |
| 129 | Alpha Storm Reed | 47.30 | 1 | 3960.0 | 0.220 | 24 | 3.00 | 0.40 | 0 | 0 | 1.1 | SM_W129 |
| 130 | Alpha Forklight | 103.20 | 1 | 4560.0 | 0.600 | 12 | 3.00 | 1.00 | 0 | 0 | 0 | SM_W130 |
| 131 | Alpha Cinder Loom | 30.10 | 1 | 2400.0 | 0.140 | 40 | 3.00 | 5.00 | 2400 | 170 | 2.5 | SM_W131 |
| 132 | Alpha Winterglass | 79.55 | 1 | 5400.0 | 0.450 | 14 | 3.20 | 2.00 | 5000 | 160 | 2 | SM_W132 |
| 133 | Alpha Verdigris | 66.65 | 1 | 6120.0 | 0.400 | 16 | 3.50 | 1.80 | 5200 | 140 | 3 | SM_W133 |
| 134 | Alpha Red Comet | 163.40 | 1 | 8880.0 | 0.500 | 10 | 4.00 | 2.80 | 6000 | 260 | 0 | SM_W134 |
| 135 | Alpha Wayfinder | 240.80 | 1 | 10200.0 | 1.100 | 6 | 4.40 | 1.00 | 3800 | 190 | 0 | SM_W135 |
| 136 | Alpha Highwater | 397.75 | 1 | 12000.0 | 2.200 | 4 | 4.50 | 3.00 | 5000 | 480 | 0 | SM_W136 |
| 137 | Alpha Starbur | 47.30 | 6 | 5040.0 | 1.000 | 8 | 3.40 | 6.00 | 8000 | 200 | 0 | SM_W137 |
| 138 | Alpha Hollow Bell | 73.10 | 4 | 3480.0 | 0.950 | 8 | 3.00 | 5.00 | 0 | 0 | 1.4 | SM_W138 |
| 139 | Alpha Quietus Coil | 139.75 | 1 | 6600.0 | 1.400 | 6 | 3.70 | 1.00 | 6500 | 300 | 2 | SM_W139 |
| 140 | Alpha Dusk Mantle | 60.20 | 1 | 7800.0 | 0.350 | 18 | 3.10 | 0.50 | 0 | 0 | 2 | SM_W140 |
| 141 | Alpha Briar Net | 124.70 | 1 | 5760.0 | 1.600 | 5 | 3.80 | 2.00 | 4400 | 210 | 1.2 | SM_W141 |
| 142 | Alpha Aegis Needle | 187.05 | 1 | 9360.0 | 0.850 | 8 | 3.30 | 0.40 | 14000 | 0 | 2.4 | SM_W142 |
| 143 | Alpha Blood Amber | 58.05 | 1 | 3720.0 | 0.300 | 20 | 3.60 | 0.70 | 0 | 0 | 1 | SM_W143 |
| 144 | Alpha Anchor Thorn | 356.90 | 1 | 4320.0 | 2.300 | 3 | 4.20 | 0.80 | 11000 | 0 | 0.8 | SM_W144 |
| 145 | Alpha Kiln Lance | 133.30 | 1 | 6840.0 | 0.700 | 10 | 3.80 | 0.30 | 0 | 0 | 3.5 | SM_W145 |
| 146 | Alpha Deepwell | 206.40 | 1 | 8160.0 | 1.700 | 5 | 4.00 | 2.00 | 3800 | 420 | 2.3 | SM_W146 |
| 147 | Alpha Rivet Bloom | 51.60 | 5 | 4080.0 | 1.050 | 7 | 3.40 | 7.00 | 9000 | 75 | 1.3 | SM_W147 |
| 148 | Alpha Null Petal | 150.50 | 1 | 8640.0 | 1.000 | 7 | 3.90 | 1.60 | 4600 | 240 | 2.5 | SM_W148 |
| 149 | Alpha Quickforge | 105.35 | 1 | 9840.0 | 0.320 | 22 | 4.30 | 0.70 | 15000 | 0 | 0 | SM_W149 |
| 150 | Light Bastion Overdrive | 90.72 | 1 | 5083.0 | 0.810 | 6 | 4.20 | 1.20 | 9500 | 140 | 0 | SM_W150 |
| 151 | Light Sunthread Overdrive | 20.74 | 1 | 6647.0 | 0.162 | 32 | 3.36 | 0.24 | 0 | 0 | 0 | SM_W151 |
| 152 | Light Gravel Choir Overdrive | 16.42 | 7 | 1876.8 | 0.765 | 7 | 3.92 | 9.60 | 0 | 0 | 0 | SM_W152 |
| 153 | Light Copperstorm Overdrive | 11.23 | 1 | 3519.0 | 0.068 | 90 | 5.60 | 4.20 | 0 | 0 | 0 | SM_W153 |
| 154 | Light Iron Finch Overdrive | 33.70 | 1 | 4848.4 | 0.225 | 24 | 4.48 | 1.80 | 12000 | 60 | 0 | SM_W154 |
| 155 | Light Linebreaker Overdrive | 198.72 | 1 | 8211.0 | 2.160 | 3 | 5.32 | 0.18 | 0 | 0 | 1.5 | SM_W155 |
| 156 | Light Stillwatch Overdrive | 250.56 | 1 | 9384.0 | 2.880 | 2 | 5.60 | 0.06 | 0 | 0 | 0 | SM_W156 |
| 157 | Light Dawnbeat Overdrive | 32.83 | 1 | 5474.0 | 0.270 | 18 | 3.64 | 0.72 | 0 | 0 | 0.8 | SM_W157 |
| 158 | Light Violet Anvil Overdrive | 127.87 | 1 | 4066.4 | 1.080 | 5 | 5.04 | 1.68 | 4200 | 280 | 0 | SM_W158 |
| 159 | Light Storm Reed Overdrive | 19.01 | 1 | 2580.6 | 0.198 | 24 | 4.20 | 0.48 | 0 | 0 | 1.1 | SM_W159 |
| 160 | Light Forklight Overdrive | 41.47 | 1 | 2971.6 | 0.540 | 12 | 4.20 | 1.20 | 0 | 0 | 0 | SM_W160 |
| 161 | Light Cinder Loom Overdrive | 12.10 | 1 | 1564.0 | 0.126 | 40 | 4.20 | 6.00 | 2400 | 170 | 2.5 | SM_W161 |
| 162 | Light Winterglass Overdrive | 31.97 | 1 | 3519.0 | 0.405 | 14 | 4.48 | 2.40 | 5000 | 160 | 2 | SM_W162 |
| 163 | Light Verdigris Overdrive | 26.78 | 1 | 3988.2 | 0.360 | 16 | 4.90 | 2.16 | 5200 | 140 | 3 | SM_W163 |
| 164 | Light Red Comet Overdrive | 65.66 | 1 | 5786.8 | 0.450 | 10 | 5.60 | 3.36 | 6000 | 260 | 0 | SM_W164 |
| 165 | Light Wayfinder Overdrive | 96.77 | 1 | 6647.0 | 0.990 | 6 | 6.16 | 1.20 | 3800 | 190 | 0 | SM_W165 |
| 166 | Light Highwater Overdrive | 159.84 | 1 | 7820.0 | 1.980 | 4 | 6.30 | 3.60 | 5000 | 480 | 0 | SM_W166 |
| 167 | Light Starbur Overdrive | 19.01 | 6 | 3284.4 | 0.900 | 8 | 4.76 | 7.20 | 8000 | 200 | 0 | SM_W167 |
| 168 | Light Hollow Bell Overdrive | 29.38 | 4 | 2267.8 | 0.855 | 8 | 4.20 | 6.00 | 0 | 0 | 1.4 | SM_W168 |
| 169 | Light Quietus Coil Overdrive | 56.16 | 1 | 4301.0 | 1.260 | 6 | 5.18 | 1.20 | 6500 | 300 | 2 | SM_W169 |
| 170 | Light Dusk Mantle Overdrive | 24.19 | 1 | 5083.0 | 0.315 | 18 | 4.34 | 0.60 | 0 | 0 | 2 | SM_W170 |
| 171 | Light Briar Net Overdrive | 50.11 | 1 | 3753.6 | 1.440 | 5 | 5.32 | 2.40 | 4400 | 210 | 1.2 | SM_W171 |
| 172 | Light Aegis Needle Overdrive | 75.17 | 1 | 6099.6 | 0.765 | 8 | 4.62 | 0.48 | 14000 | 0 | 2.4 | SM_W172 |
| 173 | Light Blood Amber Overdrive | 23.33 | 1 | 2424.2 | 0.270 | 20 | 5.04 | 0.84 | 0 | 0 | 1 | SM_W173 |
| 174 | Light Anchor Thorn Overdrive | 143.42 | 1 | 2815.2 | 2.070 | 3 | 5.88 | 0.96 | 11000 | 0 | 0.8 | SM_W174 |
| 175 | Light Kiln Lance Overdrive | 53.57 | 1 | 4457.4 | 0.630 | 10 | 5.32 | 0.36 | 0 | 0 | 3.5 | SM_W175 |
| 176 | Light Deepwell Overdrive | 82.94 | 1 | 5317.6 | 1.530 | 5 | 5.60 | 2.40 | 3800 | 420 | 2.3 | SM_W176 |
| 177 | Light Rivet Bloom Overdrive | 20.74 | 5 | 2658.8 | 0.945 | 7 | 4.76 | 8.40 | 9000 | 75 | 1.3 | SM_W177 |
| 178 | Light Null Petal Overdrive | 60.48 | 1 | 5630.4 | 0.900 | 7 | 5.46 | 1.92 | 4600 | 240 | 2.5 | SM_W178 |
| 179 | Light Quickforge Overdrive | 42.34 | 1 | 6412.4 | 0.288 | 22 | 6.02 | 0.84 | 15000 | 0 | 0 | SM_W179 |
| 180 | Medium Bastion Overdrive | 126.00 | 1 | 5980.0 | 0.810 | 6 | 4.20 | 1.20 | 9500 | 140 | 0 | SM_W180 |
| 181 | Medium Sunthread Overdrive | 28.80 | 1 | 7820.0 | 0.162 | 32 | 3.36 | 0.24 | 0 | 0 | 0 | SM_W181 |
| 182 | Medium Gravel Choir Overdrive | 22.80 | 7 | 2208.0 | 0.765 | 7 | 3.92 | 9.60 | 0 | 0 | 0 | SM_W182 |
| 183 | Medium Copperstorm Overdrive | 15.60 | 1 | 4140.0 | 0.068 | 90 | 5.60 | 4.20 | 0 | 0 | 0 | SM_W183 |
| 184 | Medium Iron Finch Overdrive | 46.80 | 1 | 5704.0 | 0.225 | 24 | 4.48 | 1.80 | 12000 | 60 | 0 | SM_W184 |
| 185 | Medium Linebreaker Overdrive | 276.00 | 1 | 9660.0 | 2.160 | 3 | 5.32 | 0.18 | 0 | 0 | 1.5 | SM_W185 |
| 186 | Medium Stillwatch Overdrive | 348.00 | 1 | 11040.0 | 2.880 | 2 | 5.60 | 0.06 | 0 | 0 | 0 | SM_W186 |
| 187 | Medium Dawnbeat Overdrive | 45.60 | 1 | 6440.0 | 0.270 | 18 | 3.64 | 0.72 | 0 | 0 | 0.8 | SM_W187 |
| 188 | Medium Violet Anvil Overdrive | 177.60 | 1 | 4784.0 | 1.080 | 5 | 5.04 | 1.68 | 4200 | 280 | 0 | SM_W188 |
| 189 | Medium Storm Reed Overdrive | 26.40 | 1 | 3036.0 | 0.198 | 24 | 4.20 | 0.48 | 0 | 0 | 1.1 | SM_W189 |
| 190 | Medium Forklight Overdrive | 57.60 | 1 | 3496.0 | 0.540 | 12 | 4.20 | 1.20 | 0 | 0 | 0 | SM_W190 |
| 191 | Medium Cinder Loom Overdrive | 16.80 | 1 | 1840.0 | 0.126 | 40 | 4.20 | 6.00 | 2400 | 170 | 2.5 | SM_W191 |
| 192 | Medium Winterglass Overdrive | 44.40 | 1 | 4140.0 | 0.405 | 14 | 4.48 | 2.40 | 5000 | 160 | 2 | SM_W192 |
| 193 | Medium Verdigris Overdrive | 37.20 | 1 | 4692.0 | 0.360 | 16 | 4.90 | 2.16 | 5200 | 140 | 3 | SM_W193 |
| 194 | Medium Red Comet Overdrive | 91.20 | 1 | 6808.0 | 0.450 | 10 | 5.60 | 3.36 | 6000 | 260 | 0 | SM_W194 |
| 195 | Medium Wayfinder Overdrive | 134.40 | 1 | 7820.0 | 0.990 | 6 | 6.16 | 1.20 | 3800 | 190 | 0 | SM_W195 |
| 196 | Medium Highwater Overdrive | 222.00 | 1 | 9200.0 | 1.980 | 4 | 6.30 | 3.60 | 5000 | 480 | 0 | SM_W196 |
| 197 | Medium Starbur Overdrive | 26.40 | 6 | 3864.0 | 0.900 | 8 | 4.76 | 7.20 | 8000 | 200 | 0 | SM_W197 |
| 198 | Medium Hollow Bell Overdrive | 40.80 | 4 | 2668.0 | 0.855 | 8 | 4.20 | 6.00 | 0 | 0 | 1.4 | SM_W198 |
| 199 | Medium Quietus Coil Overdrive | 78.00 | 1 | 5060.0 | 1.260 | 6 | 5.18 | 1.20 | 6500 | 300 | 2 | SM_W199 |
| 200 | Medium Dusk Mantle Overdrive | 33.60 | 1 | 5980.0 | 0.315 | 18 | 4.34 | 0.60 | 0 | 0 | 2 | SM_W200 |
| 201 | Medium Briar Net Overdrive | 69.60 | 1 | 4416.0 | 1.440 | 5 | 5.32 | 2.40 | 4400 | 210 | 1.2 | SM_W201 |
| 202 | Medium Aegis Needle Overdrive | 104.40 | 1 | 7176.0 | 0.765 | 8 | 4.62 | 0.48 | 14000 | 0 | 2.4 | SM_W202 |
| 203 | Medium Blood Amber Overdrive | 32.40 | 1 | 2852.0 | 0.270 | 20 | 5.04 | 0.84 | 0 | 0 | 1 | SM_W203 |
| 204 | Medium Anchor Thorn Overdrive | 199.20 | 1 | 3312.0 | 2.070 | 3 | 5.88 | 0.96 | 11000 | 0 | 0.8 | SM_W204 |
| 205 | Medium Kiln Lance Overdrive | 74.40 | 1 | 5244.0 | 0.630 | 10 | 5.32 | 0.36 | 0 | 0 | 3.5 | SM_W205 |
| 206 | Medium Deepwell Overdrive | 115.20 | 1 | 6256.0 | 1.530 | 5 | 5.60 | 2.40 | 3800 | 420 | 2.3 | SM_W206 |
| 207 | Medium Rivet Bloom Overdrive | 28.80 | 5 | 3128.0 | 0.945 | 7 | 4.76 | 8.40 | 9000 | 75 | 1.3 | SM_W207 |
| 208 | Medium Null Petal Overdrive | 84.00 | 1 | 6624.0 | 0.900 | 7 | 5.46 | 1.92 | 4600 | 240 | 2.5 | SM_W208 |
| 209 | Medium Quickforge Overdrive | 58.80 | 1 | 7544.0 | 0.288 | 22 | 6.02 | 0.84 | 15000 | 0 | 0 | SM_W209 |
| 210 | Heavy Bastion Overdrive | 166.32 | 1 | 6458.4 | 0.810 | 6 | 4.20 | 1.20 | 9500 | 140 | 0 | SM_W210 |
| 211 | Heavy Sunthread Overdrive | 38.02 | 1 | 8445.6 | 0.162 | 32 | 3.36 | 0.24 | 0 | 0 | 0 | SM_W211 |
| 212 | Heavy Gravel Choir Overdrive | 30.10 | 7 | 2384.6 | 0.765 | 7 | 3.92 | 9.60 | 0 | 0 | 0 | SM_W212 |
| 213 | Heavy Copperstorm Overdrive | 20.59 | 1 | 4471.2 | 0.068 | 90 | 5.60 | 4.20 | 0 | 0 | 0 | SM_W213 |
| 214 | Heavy Iron Finch Overdrive | 61.78 | 1 | 6160.3 | 0.225 | 24 | 4.48 | 1.80 | 12000 | 60 | 0 | SM_W214 |
| 215 | Heavy Linebreaker Overdrive | 364.32 | 1 | 10432.8 | 2.160 | 3 | 5.32 | 0.18 | 0 | 0 | 1.5 | SM_W215 |
| 216 | Heavy Stillwatch Overdrive | 459.36 | 1 | 11923.2 | 2.880 | 2 | 5.60 | 0.06 | 0 | 0 | 0 | SM_W216 |
| 217 | Heavy Dawnbeat Overdrive | 60.19 | 1 | 6955.2 | 0.270 | 18 | 3.64 | 0.72 | 0 | 0 | 0.8 | SM_W217 |
| 218 | Heavy Violet Anvil Overdrive | 234.43 | 1 | 5166.7 | 1.080 | 5 | 5.04 | 1.68 | 4200 | 280 | 0 | SM_W218 |
| 219 | Heavy Storm Reed Overdrive | 34.85 | 1 | 3278.9 | 0.198 | 24 | 4.20 | 0.48 | 0 | 0 | 1.1 | SM_W219 |
| 220 | Heavy Forklight Overdrive | 76.03 | 1 | 3775.7 | 0.540 | 12 | 4.20 | 1.20 | 0 | 0 | 0 | SM_W220 |
| 221 | Heavy Cinder Loom Overdrive | 22.18 | 1 | 1987.2 | 0.126 | 40 | 4.20 | 6.00 | 2400 | 170 | 2.5 | SM_W221 |
| 222 | Heavy Winterglass Overdrive | 58.61 | 1 | 4471.2 | 0.405 | 14 | 4.48 | 2.40 | 5000 | 160 | 2 | SM_W222 |
| 223 | Heavy Verdigris Overdrive | 49.10 | 1 | 5067.4 | 0.360 | 16 | 4.90 | 2.16 | 5200 | 140 | 3 | SM_W223 |
| 224 | Heavy Red Comet Overdrive | 120.38 | 1 | 7352.6 | 0.450 | 10 | 5.60 | 3.36 | 6000 | 260 | 0 | SM_W224 |
| 225 | Heavy Wayfinder Overdrive | 177.41 | 1 | 8445.6 | 0.990 | 6 | 6.16 | 1.20 | 3800 | 190 | 0 | SM_W225 |
| 226 | Heavy Highwater Overdrive | 293.04 | 1 | 9936.0 | 1.980 | 4 | 6.30 | 3.60 | 5000 | 480 | 0 | SM_W226 |
| 227 | Heavy Starbur Overdrive | 34.85 | 6 | 4173.1 | 0.900 | 8 | 4.76 | 7.20 | 8000 | 200 | 0 | SM_W227 |
| 228 | Heavy Hollow Bell Overdrive | 53.86 | 4 | 2881.4 | 0.855 | 8 | 4.20 | 6.00 | 0 | 0 | 1.4 | SM_W228 |
| 229 | Heavy Quietus Coil Overdrive | 102.96 | 1 | 5464.8 | 1.260 | 6 | 5.18 | 1.20 | 6500 | 300 | 2 | SM_W229 |
| 230 | Heavy Dusk Mantle Overdrive | 44.35 | 1 | 6458.4 | 0.315 | 18 | 4.34 | 0.60 | 0 | 0 | 2 | SM_W230 |
| 231 | Heavy Briar Net Overdrive | 91.87 | 1 | 4769.3 | 1.440 | 5 | 5.32 | 2.40 | 4400 | 210 | 1.2 | SM_W231 |
| 232 | Heavy Aegis Needle Overdrive | 137.81 | 1 | 7750.1 | 0.765 | 8 | 4.62 | 0.48 | 14000 | 0 | 2.4 | SM_W232 |
| 233 | Heavy Blood Amber Overdrive | 42.77 | 1 | 3080.2 | 0.270 | 20 | 5.04 | 0.84 | 0 | 0 | 1 | SM_W233 |
| 234 | Heavy Anchor Thorn Overdrive | 262.94 | 1 | 3577.0 | 2.070 | 3 | 5.88 | 0.96 | 11000 | 0 | 0.8 | SM_W234 |
| 235 | Heavy Kiln Lance Overdrive | 98.21 | 1 | 5663.5 | 0.630 | 10 | 5.32 | 0.36 | 0 | 0 | 3.5 | SM_W235 |
| 236 | Heavy Deepwell Overdrive | 152.06 | 1 | 6756.5 | 1.530 | 5 | 5.60 | 2.40 | 3800 | 420 | 2.3 | SM_W236 |
| 237 | Heavy Rivet Bloom Overdrive | 38.02 | 5 | 3378.2 | 0.945 | 7 | 4.76 | 8.40 | 9000 | 75 | 1.3 | SM_W237 |
| 238 | Heavy Null Petal Overdrive | 110.88 | 1 | 7153.9 | 0.900 | 7 | 5.46 | 1.92 | 4600 | 240 | 2.5 | SM_W238 |
| 239 | Heavy Quickforge Overdrive | 77.62 | 1 | 8147.5 | 0.288 | 22 | 6.02 | 0.84 | 15000 | 0 | 0 | SM_W239 |
| 240 | Beta Bastion Overdrive | 207.90 | 1 | 6697.6 | 0.810 | 6 | 4.20 | 1.20 | 9500 | 140 | 0 | SM_W240 |
| 241 | Beta Sunthread Overdrive | 47.52 | 1 | 8758.4 | 0.162 | 32 | 3.36 | 0.24 | 0 | 0 | 0 | SM_W241 |
| 242 | Beta Gravel Choir Overdrive | 37.62 | 7 | 2473.0 | 0.765 | 7 | 3.92 | 9.60 | 0 | 0 | 0 | SM_W242 |
| 243 | Beta Copperstorm Overdrive | 25.74 | 1 | 4636.8 | 0.068 | 90 | 5.60 | 4.20 | 0 | 0 | 0 | SM_W243 |
| 244 | Beta Iron Finch Overdrive | 77.22 | 1 | 6388.5 | 0.225 | 24 | 4.48 | 1.80 | 12000 | 60 | 0 | SM_W244 |
| 245 | Beta Linebreaker Overdrive | 455.40 | 1 | 10819.2 | 2.160 | 3 | 5.32 | 0.18 | 0 | 0 | 1.5 | SM_W245 |
| 246 | Beta Stillwatch Overdrive | 574.20 | 1 | 12364.8 | 2.880 | 2 | 5.60 | 0.06 | 0 | 0 | 0 | SM_W246 |
| 247 | Beta Dawnbeat Overdrive | 75.24 | 1 | 7212.8 | 0.270 | 18 | 3.64 | 0.72 | 0 | 0 | 0.8 | SM_W247 |
| 248 | Beta Violet Anvil Overdrive | 293.04 | 1 | 5358.1 | 1.080 | 5 | 5.04 | 1.68 | 4200 | 280 | 0 | SM_W248 |
| 249 | Beta Storm Reed Overdrive | 43.56 | 1 | 3400.3 | 0.198 | 24 | 4.20 | 0.48 | 0 | 0 | 1.1 | SM_W249 |
| 250 | Beta Forklight Overdrive | 95.04 | 1 | 3915.5 | 0.540 | 12 | 4.20 | 1.20 | 0 | 0 | 0 | SM_W250 |
| 251 | Beta Cinder Loom Overdrive | 27.72 | 1 | 2060.8 | 0.126 | 40 | 4.20 | 6.00 | 2400 | 170 | 2.5 | SM_W251 |
| 252 | Beta Winterglass Overdrive | 73.26 | 1 | 4636.8 | 0.405 | 14 | 4.48 | 2.40 | 5000 | 160 | 2 | SM_W252 |
| 253 | Beta Verdigris Overdrive | 61.38 | 1 | 5255.0 | 0.360 | 16 | 4.90 | 2.16 | 5200 | 140 | 3 | SM_W253 |
| 254 | Beta Red Comet Overdrive | 150.48 | 1 | 7625.0 | 0.450 | 10 | 5.60 | 3.36 | 6000 | 260 | 0 | SM_W254 |
| 255 | Beta Wayfinder Overdrive | 221.76 | 1 | 8758.4 | 0.990 | 6 | 6.16 | 1.20 | 3800 | 190 | 0 | SM_W255 |
| 256 | Beta Highwater Overdrive | 366.30 | 1 | 10304.0 | 1.980 | 4 | 6.30 | 3.60 | 5000 | 480 | 0 | SM_W256 |
| 257 | Beta Starbur Overdrive | 43.56 | 6 | 4327.7 | 0.900 | 8 | 4.76 | 7.20 | 8000 | 200 | 0 | SM_W257 |
| 258 | Beta Hollow Bell Overdrive | 67.32 | 4 | 2988.2 | 0.855 | 8 | 4.20 | 6.00 | 0 | 0 | 1.4 | SM_W258 |
| 259 | Beta Quietus Coil Overdrive | 128.70 | 1 | 5667.2 | 1.260 | 6 | 5.18 | 1.20 | 6500 | 300 | 2 | SM_W259 |
| 260 | Beta Dusk Mantle Overdrive | 55.44 | 1 | 6697.6 | 0.315 | 18 | 4.34 | 0.60 | 0 | 0 | 2 | SM_W260 |
| 261 | Beta Briar Net Overdrive | 114.84 | 1 | 4945.9 | 1.440 | 5 | 5.32 | 2.40 | 4400 | 210 | 1.2 | SM_W261 |
| 262 | Beta Aegis Needle Overdrive | 172.26 | 1 | 8037.1 | 0.765 | 8 | 4.62 | 0.48 | 14000 | 0 | 2.4 | SM_W262 |
| 263 | Beta Blood Amber Overdrive | 53.46 | 1 | 3194.2 | 0.270 | 20 | 5.04 | 0.84 | 0 | 0 | 1 | SM_W263 |
| 264 | Beta Anchor Thorn Overdrive | 328.68 | 1 | 3709.4 | 2.070 | 3 | 5.88 | 0.96 | 11000 | 0 | 0.8 | SM_W264 |
| 265 | Beta Kiln Lance Overdrive | 122.76 | 1 | 5873.3 | 0.630 | 10 | 5.32 | 0.36 | 0 | 0 | 3.5 | SM_W265 |
| 266 | Beta Deepwell Overdrive | 190.08 | 1 | 7006.7 | 1.530 | 5 | 5.60 | 2.40 | 3800 | 420 | 2.3 | SM_W266 |
| 267 | Beta Rivet Bloom Overdrive | 47.52 | 5 | 3503.4 | 0.945 | 7 | 4.76 | 8.40 | 9000 | 75 | 1.3 | SM_W267 |
| 268 | Beta Null Petal Overdrive | 138.60 | 1 | 7418.9 | 0.900 | 7 | 5.46 | 1.92 | 4600 | 240 | 2.5 | SM_W268 |
| 269 | Beta Quickforge Overdrive | 97.02 | 1 | 8449.3 | 0.288 | 22 | 6.02 | 0.84 | 15000 | 0 | 0 | SM_W269 |
| 270 | Alpha Bastion Overdrive | 270.90 | 1 | 7176.0 | 0.810 | 6 | 4.20 | 1.20 | 9500 | 140 | 0 | SM_W270 |
| 271 | Alpha Sunthread Overdrive | 61.92 | 1 | 9384.0 | 0.162 | 32 | 3.36 | 0.24 | 0 | 0 | 0 | SM_W271 |
| 272 | Alpha Gravel Choir Overdrive | 49.02 | 7 | 2649.6 | 0.765 | 7 | 3.92 | 9.60 | 0 | 0 | 0 | SM_W272 |
| 273 | Alpha Copperstorm Overdrive | 33.54 | 1 | 4968.0 | 0.068 | 90 | 5.60 | 4.20 | 0 | 0 | 0 | SM_W273 |
| 274 | Alpha Iron Finch Overdrive | 100.62 | 1 | 6844.8 | 0.225 | 24 | 4.48 | 1.80 | 12000 | 60 | 0 | SM_W274 |
| 275 | Alpha Linebreaker Overdrive | 593.40 | 1 | 11592.0 | 2.160 | 3 | 5.32 | 0.18 | 0 | 0 | 1.5 | SM_W275 |
| 276 | Alpha Stillwatch Overdrive | 748.20 | 1 | 13248.0 | 2.880 | 2 | 5.60 | 0.06 | 0 | 0 | 0 | SM_W276 |
| 277 | Alpha Dawnbeat Overdrive | 98.04 | 1 | 7728.0 | 0.270 | 18 | 3.64 | 0.72 | 0 | 0 | 0.8 | SM_W277 |
| 278 | Alpha Violet Anvil Overdrive | 381.84 | 1 | 5740.8 | 1.080 | 5 | 5.04 | 1.68 | 4200 | 280 | 0 | SM_W278 |
| 279 | Alpha Storm Reed Overdrive | 56.76 | 1 | 3643.2 | 0.198 | 24 | 4.20 | 0.48 | 0 | 0 | 1.1 | SM_W279 |
| 280 | Alpha Forklight Overdrive | 123.84 | 1 | 4195.2 | 0.540 | 12 | 4.20 | 1.20 | 0 | 0 | 0 | SM_W280 |
| 281 | Alpha Cinder Loom Overdrive | 36.12 | 1 | 2208.0 | 0.126 | 40 | 4.20 | 6.00 | 2400 | 170 | 2.5 | SM_W281 |
| 282 | Alpha Winterglass Overdrive | 95.46 | 1 | 4968.0 | 0.405 | 14 | 4.48 | 2.40 | 5000 | 160 | 2 | SM_W282 |
| 283 | Alpha Verdigris Overdrive | 79.98 | 1 | 5630.4 | 0.360 | 16 | 4.90 | 2.16 | 5200 | 140 | 3 | SM_W283 |
| 284 | Alpha Red Comet Overdrive | 196.08 | 1 | 8169.6 | 0.450 | 10 | 5.60 | 3.36 | 6000 | 260 | 0 | SM_W284 |
| 285 | Alpha Wayfinder Overdrive | 288.96 | 1 | 9384.0 | 0.990 | 6 | 6.16 | 1.20 | 3800 | 190 | 0 | SM_W285 |
| 286 | Alpha Highwater Overdrive | 477.30 | 1 | 11040.0 | 1.980 | 4 | 6.30 | 3.60 | 5000 | 480 | 0 | SM_W286 |
| 287 | Alpha Starbur Overdrive | 56.76 | 6 | 4636.8 | 0.900 | 8 | 4.76 | 7.20 | 8000 | 200 | 0 | SM_W287 |
| 288 | Alpha Hollow Bell Overdrive | 87.72 | 4 | 3201.6 | 0.855 | 8 | 4.20 | 6.00 | 0 | 0 | 1.4 | SM_W288 |
| 289 | Alpha Quietus Coil Overdrive | 167.70 | 1 | 6072.0 | 1.260 | 6 | 5.18 | 1.20 | 6500 | 300 | 2 | SM_W289 |
| 290 | Alpha Dusk Mantle Overdrive | 72.24 | 1 | 7176.0 | 0.315 | 18 | 4.34 | 0.60 | 0 | 0 | 2 | SM_W290 |
| 291 | Alpha Briar Net Overdrive | 149.64 | 1 | 5299.2 | 1.440 | 5 | 5.32 | 2.40 | 4400 | 210 | 1.2 | SM_W291 |
| 292 | Alpha Aegis Needle Overdrive | 224.46 | 1 | 8611.2 | 0.765 | 8 | 4.62 | 0.48 | 14000 | 0 | 2.4 | SM_W292 |
| 293 | Alpha Blood Amber Overdrive | 69.66 | 1 | 3422.4 | 0.270 | 20 | 5.04 | 0.84 | 0 | 0 | 1 | SM_W293 |
| 294 | Alpha Anchor Thorn Overdrive | 428.28 | 1 | 3974.4 | 2.070 | 3 | 5.88 | 0.96 | 11000 | 0 | 0.8 | SM_W294 |
| 295 | Alpha Kiln Lance Overdrive | 159.96 | 1 | 6292.8 | 0.630 | 10 | 5.32 | 0.36 | 0 | 0 | 3.5 | SM_W295 |
| 296 | Alpha Deepwell Overdrive | 247.68 | 1 | 7507.2 | 1.530 | 5 | 5.60 | 2.40 | 3800 | 420 | 2.3 | SM_W296 |
| 297 | Alpha Rivet Bloom Overdrive | 61.92 | 5 | 3753.6 | 0.945 | 7 | 4.76 | 8.40 | 9000 | 75 | 1.3 | SM_W297 |
| 298 | Alpha Null Petal Overdrive | 180.60 | 1 | 7948.8 | 0.900 | 7 | 5.46 | 1.92 | 4600 | 240 | 2.5 | SM_W298 |
| 299 | Alpha Quickforge Overdrive | 126.42 | 1 | 9052.8 | 0.288 | 22 | 6.02 | 0.84 | 15000 | 0 | 0 | SM_W299 |
