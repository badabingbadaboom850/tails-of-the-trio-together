# Tails of the Trio: Together — opening chapter

Separate campaign work starts at phone-tested source commit
`3e7927e388f8cb4c4cbc71e7967511fb2d32a512`, itself based on seasonal source
`8007203b24ffa73a1ba85c0c51a86e9ac1009d86`. Later binary-only solo fixes have not
been reconstructed here. Never overwrite the wife's solo save or automatically
replace the live phone prototype with this candidate.

## Implemented first pass

- Thirty-six dialogue entries across New Bark, home, Elm's lab, Route 29,
  Cherrygrove, Route 31 and Violet Gym acknowledge both travelers. The lab,
  tour and Gym preserve their directions and services. Dialogue uses “you two”
  so it works from either player's perspective without changing saved names.
- Bijuu's existing chase becomes a reunion with her two people. It still
  requires each player to bring a Poke Ball and recruit her independently;
  her battle level, catch outcome and PC handling are preserved.
- The lab aide's existing one-time gift is three Potions instead of one.
  Full-Bag failure retains the original retry path and does not advance state.
- Both friendly New Bark rivals retain all three Fidough, now levels 4/5/5
  instead of 5/5/5. Existing healing and friendly loss handling remain.
- Rod's birds are 9/9 instead of 10/10; Abe's are 10/10 instead of 10/11.
  Normal Falkner keeps his 11/11/12 curve and Oran Berry ace. A Hoothoot with
  Tackle/Gust/Growl replaces the high-Defense Gligar and its Poison Sting/Harden.
  His guide describes the actual revised party. Hard parties are unchanged.

## Current co-op boundary

Each phone runs its own battles, party, inventory, story events and Badges.
Encouragement and meeting-point dialogue do not synchronize progression or
detect whether the other player is physically present. No two-player gates,
shared boss AI, shared rewards, duplicate starter grants or new saved state
are introduced. The existing sprite bridge is byte-for-byte unchanged.

The live phone app pins a specific game hash and starter snapshots. This new
ROM cannot simply replace its asset: a later separate app release needs the
new hash, separately named rooms/saves, compatible fresh story fixtures and
two-phone testing. The current public game remains the user's working build.

## Validation and playtest route

Run `python3 tools/duo/validate_opening.py` after Pory generation, then the
normal ROM build. The audit compares all non-text event commands and map
objects against the frozen base, except the explicit Potion quantity change,
and checks that only the five intended Normal trainer records changed.

Start two fresh stories (not the New Bark connection-test snapshots), visit
Mom and Elm, choose starters separately, finish each friendly rival fight,
take the lab gifts, and meet at Cherrygrove. Confirm the tour works when
accepted or declined. Recruit Bijuu on each save; test a full party and a
missing Poke Ball. Meet in Violet, fight Rod/Abe/Falkner independently, confirm
the Badge and TM each arrive once, then save/reload and meet outside.

Compilation, source audits, two-emulator bridge checks and actual human
playthroughs are separate results. This is the first opening revision, not
a finished Johto-wide duo campaign.
