# Independent source review

Scope: read-only gameplay/config review of Source/IronDawn and Config. No build or runtime tests run by reviewer; root owns final verification. Findings below are source-confirmed except where runtime reproduction is explicitly requested. No source edits.

## P1 — Normal weapon traces cannot hit robots
- Location: Source/IronDawn/IDRobot.cpp:23, 38, 43, 51, 195–197.
- Capsule keeps the engine Pawn collision profile; UE5.4.4 Engine/Config/BaseEngine.ini:2872 explicitly sets Visibility to Ignore for Pawn. Body, cannon and legs all use NoCollision; inherited skeletal mesh has no geometry. Both weapon traces use ECC_Visibility. Therefore normal fire passes through every robot and cannot enter the damage branch. Damage-driven orbital/titan charge and deaths consequently cannot occur during ordinary play.
- Fix: explicitly make the robot capsule block ECC_Visibility (or introduce a dedicated weapon channel consistently). Add an integration test that spawns two robots, performs the actual trace/damage path, and observes health or shield loss. Helper arithmetic tests do not exercise this failure.

## P2 — Joining humans unbalance the advertised 6v6 match
- Location: Source/IronDawn/IDGameMode.cpp:17–18.
- PostLogin removes the first AI it finds before assigning the new human using NextTeam. After the initial host and eleven bots reach 6v6, the next human is red, but removal is independent of team. Removing a blue AI produces 5 blue versus 7 red. FillBots only runs once, and even rerunning it would not fix an existing total of twelve. A disconnect also leaves the team short because there is no Logout refill.
- Fix: choose the joining human's team first and replace a bot of that team; handle departures with a delayed refill while respecting six controllers per team. Verify a host, second client, and disconnect/rejoin sequence by counting PlayerStates per team.

## P2 — Match completion offers no usable mobile replay action
- Location: Source/IronDawn/IDHUD.cpp:45–47; Source/IronDawn/IDGameMode.cpp:22, 50.
- Ended matches permanently stop ticking and respawning. HUD only tells the user to type an open command into the console; no touch button, travel/restart controller RPC, or automatic next round exists. On the intended touch-only phone flow, after one round the player cannot start another match from the game UI.
- Fix: expose an authority-controlled replay/next-round action with a touch button, including an appropriate host/server permission policy. Verify finishing a round and starting a second without a keyboard/console.

## P2 — Hangar clicks also drive combat input
- Location: Source/IronDawn/IDHUD.cpp:19–20, 33, 58–64; Source/IronDawn/IDRobot.cpp:326–327.
- Opening the hangar only shows the cursor; pawn input remains in game mode. Left-click on SELECT, CHANGE CLASS, or UPGRADE simultaneously reaches the pawn Fire action. Keyboard movement and combat actions likewise remain active underneath the hangar. The hangar can unintentionally fire a weapon and consume ammunition or expose the player while interacting with its UI.
- Fix: use an explicit UI input mode or gate pawn combat/movement inputs while the local hangar is active; stop held fire when entering via either H or touch. Verify mouse clicks and held keyboard inputs with the hangar open.

No additional packaging hard error established from reviewed config. Android/iOS packaging and network behavior still require root verification. Broad feature completeness is intentionally outside this review.
