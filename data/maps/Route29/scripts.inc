
Route29_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route29_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

Route29_OnTransition: 
	callnative SetTimeBasedEncounters
	end

Route29_Trigger_Monview::
	special SpawnCameraObject
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkUp1 
	waitmovement 0
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkUp1
	waitmovement 0
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkUp1
	waitmovement 0
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkUp1
	waitmovement 0
	message Route29_Text_PressAorB
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_CAMERA, Common_Movement_WalkDown1
	waitmovement 0
	special RemoveCameraObject
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	waitmovement 0
	end

Route29_Text_PressAorB:
	.string "Press A or B to stop viewing.$"

Route29_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, Route29_EventScript_OldMan2
	msgbox Route29_Text_OldMan1, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_OldMan2::
	msgbox Route29_Text_OldMan2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route29_EventScript_OldMan_Tutorial
	waitmessage
	msgbox Route29_Text_OldManDeclined, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_OldMan_Tutorial::
	msgbox Route29_Text_OldManExplanation, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_Lass::
	lock
	faceplayer
	msgbox Route29_Text_Lass, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_Youngster::
	lock
	faceplayer
	msgbox Route29_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end


Route29_EventScript_Tuscany::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SILK_SCARF, Route29_EventScript_TuscanyCompleted
	msgbox Route29_Text_MeetTuscany, MSGBOX_DEFAULT
	closemessage
	multichoice 20, 0, MULTI_DAYS_OF_WEEK, FALSE
	switch VAR_RESULT
	case 0, Route29_EventScript_TuscanyNope
	case 1, Route29_EventScript_TuscanyNope
	case 2, Route29_EventScript_TuscanyYes
	case 3, Route29_EventScript_TuscanyNope
	case 4, Route29_EventScript_TuscanyNope
	case 5, Route29_EventScript_TuscanyNope
	case 6, Route29_EventScript_TuscanyNope
	case 7 Route29_EventScript_TuscanyCancel
	case MULTI_B_PRESSED, Route29_EventScript_TuscanyCancel
	closemessage
	release
	end
Route29_EventScript_TuscanyYes::
	msgbox Route29_Text_TuscanyGivesGift, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_SILK_SCARF
	msgbox Route29_Text_TuscanyGaveGift, MSGBOX_DEFAULT
	closemessage
	release
	end
Route29_EventScript_TuscanyNope::
	msgbox Route29_Text_TuscanyNope, MSGBOX_DEFAULT
	closemessage
	release
	end
Route29_EventScript_TuscanyCancel::
	closemessage
	release
	end
Route29_EventScript_TuscanyCompleted::
	msgbox Route29_Text_TuscanyTuesday, MSGBOX_DEFAULT
	closemessage
	release
	end



Route29_EventScript_Girl::
	lock
	faceplayer
	msgbox Route29_Text_Girl, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_NIGHT_POKEMON, Route29_EventScript_Boy2
	msgbox Route29_Text_Boy_WaitingForDay, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_Boy2::
	msgbox Route29_Text_Boy_WaitingForNight, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_EventScript_Sign::
	lock
	msgbox Route29_Text_Sign1, MSGBOX_SIGN
	closemessage
	release
	end

Route29_Text_OldMan1:
	.string "Pokémon hide in the grass.\n"
	.string "Who knows when they'll pop out…$"

Route29_Text_OldMan2:
	.string "I've seen you a couple times.\n"
	.string "How many Pokémon have you caught?\p"
	.string "Would you like me to tell you\n"
	.string "how to catch Pokémon?$"

Route29_Text_OldManExplanation:
	.string "If you weaken them first,\n"
	.string "Pokémon are easier to catch.\p"
	.string "Then, throw a ball at them from\n"
	.string "your bag! Any ball will do.\p"
	.string "If you want to learn more,\n"
	.string "go to the Academy in Violet City!\p"
	.string "The students there know a lot\n"
	.string "about Pokémon.$"

Route29_Text_OldManDeclined:
	.string "Oh. Fine, then.\p"
	.string "Check every route to find\n"
	.string "different types of Pokémon.\p"
	.string "Your Pokédex shows where you can\n"
	.string "find them too!\p"
	.string "If you want to learn more,\n"
	.string "go to the Academy in Violet City!\p"
	.string "The students know a lot about\n"
	.string "Pokémon.$"

Route29_Text_Youngster:
	.string "You two heading west?\n"
	.string "Cherrygrove is that way.\p"
	.string "If a team is tired, rest\n"
	.string "before the next patch of\p"
	.string "grass. Taking a break\n"
	.string "together counts as a plan!$"

Route29_Text_Lass:
	.string "These ledges are one-way.\n"
	.string "Hop south to head home.\p"
	.string "If you get separated,\n"
	.string "meet by the town sign.\p"
	.string "Penny checked the route.\n"
	.string "Very thorough. Very long.$"

Route29_Text_Girl:
	.string "I wanted to take a break,\n"
	.string "so I saved to record my progress.\p"
	.string "A traveler says Penny is so long\n"
	.string "she wrapped around the earth twice.\p"
	.string "I thought it was a tall tale, then\n"
	.string "she came around again!$"

Route29_Text_Boy_WaitingForDay:
	.string "I'm waiting for Pokémon that\n"
	.string "appear only later in the day.$"

Route29_Text_Boy_WaitingForNight:
	.string "I'm waiting for Pokémon that\n"
	.string "appear only at night.$"

Route29_Text_MeetTuscany:
	.string "Tuscany: I do believe that this\n"
	.string "is the first time we've met?\p"
	.string "I'm Tuscany of the Weekday Family.\p"
	.string "If you can guess my favorite day,\n"
	.string "I'll give you a reward.$"

Route29_Text_TuscanyNope:
	.string "Not quite!$"

Route29_Text_TuscanyGivesGift:
	.string "Yes! By way of introduction,\n"
	.string "please accept this gift, a Silk\l"
	.string "Scarf.$"

Route29_Text_TuscanyGaveGift:
	.string "Tuscany: Wouldn't you agree\n"
	.string "that it is most adorable?\p"
	.string "It strengthens Normal-type\n"
	.string "moves.\p"
	.string "I am certain it will be of use.$"

Route29_Text_TuscanyTuesday:
	.string "Tuscany: Have you met Monica,\n"
	.string "my older sister?\p"
	.string "Or my younger brother, Wesley?\p"
	.string "I am the third of seven\n"
	.string "children.$"

Route29_Text_Sign1:
	.string "Route 29\p"
	.string "Cherrygrove City - New Bark Town$"

Route29_EventScript_AuntSusan::
	lock
	faceplayer
	msgbox Route29_Text_AuntSusan, MSGBOX_DEFAULT
	goto_if_set FLAG_IS_CHAMPION, Route29_EventScript_AuntSusan_Family_Champion
	goto_if_set FLAG_BADGE08_GET, Route29_EventScript_AuntSusan_Family_EightBadges
	goto_if_ge VAR_TRIO_RESEARCH_STATE, 9, Route29_EventScript_AuntSusan_Family_Scrapbook
	goto_if_set FLAG_BADGE03_GET, Route29_EventScript_AuntSusan_Family_Goldenrod
	goto_if_set FLAG_BADGE01_GET, Route29_EventScript_AuntSusan_Family_Violet
	goto Route29_EventScript_AuntSusan_Family_Early

Route29_Text_AuntSusan:
	.string "Oh! Sorry, you scared me!\p"
	.string "Your brother has been\n"
	.string "hiding behind doors in\p"
	.string "the dark, so I've been\n"
	.string "on edge!$"

Route29_EventScript_Greg::
	trainerbattle_single TRAINER_GREG_ROUTE_29, Route29_Text_GregSeen, Route29_Text_GregBeaten
	goto_if_set FLAG_GREG_WAWA_REWARDED, Route29_EventScript_Greg_AfterReward
	giveitem ITEM_POTION
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GREG_WAWA_REWARDED
	msgbox Route29_Text_GregWawa, MSGBOX_DEFAULT
	end
Route29_EventScript_Greg_AfterReward::
	goto_if_set FLAG_IS_CHAMPION, Route29_EventScript_GregChampion
	goto_if_set FLAG_BADGE08_GET, Route29_EventScript_GregLeague
	goto_if_set FLAG_BADGE03_GET, Route29_EventScript_GregGoldenrod
	msgbox Route29_Text_GregAlreadyPaid, MSGBOX_DEFAULT
	end

Route29_Text_GregSeen:
	.string "Greg: Susan says I need a\n"
	.string "hobby. This is my hobby!\p"
	.string "All six are level 99!$"

Route29_Text_GregBeaten:
	.string "Greg: I was distracted by\n"
	.string "Riko's eyebrows!$"

Route29_Text_GregWawa:
	.string "Greg: One tiny Wawa. Do\n"
	.string "not tell Susan about this.$"

Route29_Text_GregAlreadyPaid:
	.string "Greg: That Wawa was the\n"
	.string "whole prize budget.$"



Route29_EventScript_AuntSusan_Family_Champion:
	msgbox Route29_EventScript_AuntSusan_Family_Text_Champion, MSGBOX_DEFAULT
	goto Route29_EventScript_AuntSusan_Family_End

Route29_EventScript_AuntSusan_Family_Text_Champion:
	.string "Susan: A Champion in the\n"
	.string "family! Greg says he could\p"
	.string "have done it. Funny how he\n"
	.string "has not.$"

Route29_EventScript_AuntSusan_Family_EightBadges:
	msgbox Route29_EventScript_AuntSusan_Family_Text_EightBadges, MSGBOX_DEFAULT
	goto Route29_EventScript_AuntSusan_Family_End

Route29_EventScript_AuntSusan_Family_Text_EightBadges:
	.string "Susan: The girls can\n"
	.string "handle the League. I am\p"
	.string "less sure Greg can handle\n"
	.string "being left out of the\p"
	.string "newspaper.$"

Route29_EventScript_AuntSusan_Family_Scrapbook:
	msgbox Route29_EventScript_AuntSusan_Family_Text_Scrapbook, MSGBOX_DEFAULT
	goto Route29_EventScript_AuntSusan_Family_End

Route29_EventScript_AuntSusan_Family_Text_Scrapbook:
	.string "Susan: I read the purse\n"
	.string "story! Penny noticed what\p"
	.string "everyone else missed. She\n"
	.string "has always been worth\p"
	.string "listening to.$"

Route29_EventScript_AuntSusan_Family_Goldenrod:
	msgbox Route29_EventScript_AuntSusan_Family_Text_Goldenrod, MSGBOX_DEFAULT
	goto Route29_EventScript_AuntSusan_Family_End

Route29_EventScript_AuntSusan_Family_Text_Goldenrod:
	.string "Susan: Bring back a little\n"
	.string "story from Goldenrod. Riko\p"
	.string "will tell me about the\n"
	.string "shops. Bijuu will edit the\p"
	.string "facts.$"

Route29_EventScript_AuntSusan_Family_Violet:
	msgbox Route29_EventScript_AuntSusan_Family_Text_Violet, MSGBOX_DEFAULT
	goto Route29_EventScript_AuntSusan_Family_End

Route29_EventScript_AuntSusan_Family_Text_Violet:
	.string "Susan: Greg says the girls\n"
	.string "need more training. I say\p"
	.string "he needs a hobby that is\n"
	.string "not bothering his sister.$"

Route29_EventScript_AuntSusan_Family_Early:
	msgbox Route29_EventScript_AuntSusan_Family_Text_Early, MSGBOX_DEFAULT
	goto Route29_EventScript_AuntSusan_Family_End

Route29_EventScript_AuntSusan_Family_Text_Early:
	.string "Susan: Penny can sit\n"
	.string "beside me. If Greg jumps\p"
	.string "out again, Riko can do the\n"
	.string "barking for both of us.$"

Route29_EventScript_AuntSusan_Family_End:
	closemessage
	release
	end


Route29_EventScript_GregChampion::
	msgbox Route29_Text_GregChampion, MSGBOX_DEFAULT
	end

Route29_Text_GregChampion:
	.string "Greg: The League let you\n"
	.string "win. I am still the final\p"
	.string "boss of this family.$"

Route29_EventScript_GregLeague::
	msgbox Route29_Text_GregLeague, MSGBOX_DEFAULT
	end

Route29_Text_GregLeague:
	.string "Greg: Eight Badges? I have\n"
	.string "six level 99 Pokemon. Six\p"
	.string "is more than eight. Wait.$"

Route29_EventScript_GregGoldenrod::
	msgbox Route29_Text_GregGoldenrod, MSGBOX_DEFAULT
	end

Route29_Text_GregGoldenrod:
	.string "Greg: Whitney cried? I\n"
	.string "would never cry over a\p"
	.string "battle. My eyes are just\n"
	.string "sweating.$"

Route29ExNightNpc::
	msgbox Route29ExNightNpc_Text_0, MSGBOX_NPC
	return


Route29ExNightNpc_Text_0:
	.string "I'm checking my Pokégear for a map\n"
	.string "to see where I am going!$"
