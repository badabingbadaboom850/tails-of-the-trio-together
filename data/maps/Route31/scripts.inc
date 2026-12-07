
Route31_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route31_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

Route31_EventScript_BijuuEncounter::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_FIRST_BALLS, Route31_EventScript_BijuuTooShy
	checkitem ITEM_POKE_BALL, 1
	goto_if_eq VAR_RESULT, TRUE, Route31_EventScript_BijuuChaseCheck
	msgbox Route31_Text_BijuuTooShy, MSGBOX_NPC
	release
	end

Route31_EventScript_BijuuChaseCheck::
	goto_if_eq VAR_ROUTE31_BIJUU_CHASE, 0, Route31_EventScript_BijuuChase1
	goto_if_eq VAR_ROUTE31_BIJUU_CHASE, 1, Route31_EventScript_BijuuChase2
	goto Route31_EventScript_BijuuReadyToBattle

Route31_EventScript_BijuuChase1::
	msgbox Route31_Text_BijuuSpotted, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE31_BIJUU, Route31_Movement_BijuuRun1
	waitmovement 0
	setobjectxyperm LOCALID_ROUTE31_BIJUU, 32, 12
	setvar VAR_ROUTE31_BIJUU_CHASE, 1
	msgbox Route31_Text_BijuuRun1, MSGBOX_DEFAULT
	closemessage
	release
	end

Route31_EventScript_BijuuChase2::
	msgbox Route31_Text_BijuuRun2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE31_BIJUU, Route31_Movement_BijuuRun2
	waitmovement 0
	setobjectxyperm LOCALID_ROUTE31_BIJUU, 36, 12
	setvar VAR_ROUTE31_BIJUU_CHASE, 2
	msgbox Route31_Text_BijuuRun3, MSGBOX_DEFAULT
	closemessage
	release
	end

Route31_EventScript_BijuuReadyToBattle::
	msgbox Route31_Text_BijuuAppears, MSGBOX_DEFAULT
	playmoncry SPECIES_BIJUU, CRY_MODE_ENCOUNTER
	setwildbattle SPECIES_BIJUU, 8
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route31_EventScript_BijuuCaught
	release
	end

Route31_EventScript_BijuuTooShy::
	msgbox Route31_Text_BijuuTooShy, MSGBOX_NPC
	release
	end

Route31_EventScript_BijuuCaught::
	removeobject LOCALID_ROUTE31_BIJUU
	setflag FLAG_CAUGHT_BIJUU
	msgbox Route31_Text_BijuuCaught, MSGBOX_DEFAULT
	release
	end

Route31_Text_BijuuAppears:
	.string "Bijuu leans toward you.\n"
	.string "Time to invite her along!\p"
	.string "Keep a Poke Ball ready.\n"
	.string "Your partner recruits her\p"
	.string "for their own team, too.\n"
	.string "No sister left behind!$"

Route31_Text_BijuuTooShy:
	.string "A shy cat watches from the\n"
	.string "grass.\p"
	.string "It copies your movements, then\n"
	.string "hides.\p"
	.string "You should come back with\n"
	.string "Poke Balls.$"

Route31_Text_BijuuCaught:
	.string "Bijuu found her people.\n"
	.string "The trio is together!\p"
	.string "If your party was full,\n"
	.string "she is waiting in the PC.\p"
	.string "Meet your partner before\n"
	.string "heading west to Violet.$"

Route31_OnTransition: 
	callnative SetTimeBasedEncounters
	end

Route31_EventScript_Bugcatcher_Wade::
	trainerbattle_single TRAINER_WADE, Route31_Text_BugCatcherWade1_Seen, Route31_Text_BugCatcherWade1_Beaten
	msgbox Route31_Text_BugCatcherWade1_After, MSGBOX_AUTOCLOSE
	end

Route31_EventScript_Youngster::
	lock
	faceplayer
	msgbox Route31_Text_CooltrainerM, MSGBOX_DEFAULT
	closemessage
	release
	end

Route31_EventScript_SleepyMan::
	lock
	faceplayer
	goto_if_eq VAR_KENYA, 1, Route31_EventScript_SleepyMan_AskForKenya
	msgbox Route31_Text_SleepyMan, MSGBOX_DEFAULT
	closemessage
	release
	end

Route31_EventScript_SleepyMan_AskForKenya::
	msgbox Route31_Text_SleepyManGotMail MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE, Route31_EventScript_SleepyMan_GiveKenya
	msgbox Route31_Text_SleepyManFail, MSGBOX_DEFAULT
	closemessage
	release
	end

Route31_EventScript_SleepyMan_GiveKenya::
	removenamedmon 1
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Route31_EventScript_SleepyMan_Fail
	msgbox Route31_Text_HandOverMailMon, MSGBOX_DEFAULT
	delay 55
	callnative UpdateFollowingPokemon
	msgbox Route31_Text_ReadingMail, MSGBOX_DEFAULT
	msgbox Route31_Text_DescribeNightmare, MSGBOX_DEFAULT
	closemessage
	setvar VAR_KENYA, 2
	release
	end

Route31_EventScript_SleepyMan_Fail::
	msgbox Route31_Text_SleepyManFail, MSGBOX_DEFAULT
	release
	end


Route31_EventScript_Boy::
	lock
	faceplayer
	msgbox Route31_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

Route31_EventScript_DarkCaveSign::
	lock
	msgbox Route31_Text_DarkCaveSign, MSGBOX_SIGN
	closemessage
	release
	end

Route31_EventScript_Sign::
	lock
	msgbox Route31_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

Route31_EventScript_ItemPokeBall::
	finditem ITEM_POKE_BALL
	end

Route31_EventScript_ItemAntidote::
	finditem ITEM_ANTIDOTE
	end

Route31_Text_CooltrainerM:
	.string "Dark Cave…\p"
	.string "If Pokémon could light it up,\n"
	.string "I'd explore it.$"

Route31_Text_BugCatcherWade1_Seen:
	.string "I caught a bunch of Pokémon.\n"
	.string "Let me battle with you!$"

Route31_Text_BugCatcherWade1_Beaten:
	.string "Awwwww…$"

Route31_Text_BugCatcherWade1_After:
	.string "You can catch Pokémon even if\n"
	.string "you have six with you.\p"
	.string "If you catch one, it'll go to\n"
	.string "your Box automatically.$"

Route31_Text_SleepyMan:
	.string "… Hnuurg… Huh?\p"
	.string "I walked too far today looking\n"
	.string "for Pokémon.\p"
	.string "My feet hurt and I'm sleepy…\p"
	.string "If I were a wild Pokémon, I'd\n"
	.string "be easy to catch…\p"
	.string "…Zzzz…$"

Route31_Text_SleepyManGotMail:
	.string "…Zzzz… Huh?\p"
	.string "What's that? You have Mail\n"
	.string "for me?$"

Route31_Text_SleepyManFail:
	.string "…Zzzz…$"

Route31_Text_HandOverMailMon:
	.string "{PLAYER} handed over the\n"
	.string "Pokémon holding the Mail.$"

Route31_Text_ReadingMail:
	.string "Let's see…\p"
	.string "Thanks for bringing this to\n"
	.string "me.\p"
	.string "My friend's a good guy, and\n"
	.string "you're swell too!\p"
	.string "I'd like to do something good\n"
	.string "in return too!\p"
	.string "I know! I want you to have\n"
	.string "this!$"

Route31_Text_DescribeNightmare:
	.string "That TM contains Torment.\p"
	.string "It's a wicked move that\n"
	.string "makes the enemy super nervous and\l"
	.string "stops them from using the same\p"
	.string "move multiple times in a row.$"

Route31_Text_WrongMail:
	.string "This Mail isn't for me.$"

Route31_Text_MissingMail:
	.string "Why is this Pokémon so special?\p"
	.string "It doesn't have any Mail.$"

Route31_Text_DeclinedToHandOverMail:
	.string "What? You don't want\n"
	.string "anything?$"

Route31_Text_CantTakeLastMon:
	.string "If I take that Pokémon from\n"
	.string "you,\p"
	.string "what are you going to use in\n"
	.string "battle?$"

Route31_Text_Youngster:
	.string "I found a good Pokémon in Dark\n"
	.string "Cave.\p"
	.string "I'm going to raise it to take\n"
	.string "on Falkner.\p"
	.string "He's the leader of Violet\n"
	.string "City's Gym.$"

Route31_Text_Sign:
	.string "Route 31\p"
	.string "Violet City - Cherrygrove City$"

Route31_Text_DarkCaveSign:
	.string "Dark Cave$"

Route31_Expert::
	lock
	faceplayer
	goto_if_set FLAG_ROUTE31_EXPERT, Route31_Expert_2
	msgbox Route31_Expert_Text_1
	goto_if_set FLAG_ROUTE31_EXPERT_QUALIFIED, Route31_Expert_5
	checktrainerflag TRAINER_WADE
	goto_if 1, Route31_Expert_9
Route31_Expert_4:
	release
	end

Route31_Expert_2:
	setflag FLAG_ROUTE31_EXPERT_QUALIFIED
	msgbox Route31_Expert_Text_0
	release
	end

Route31_Expert_5:
	setflag FLAG_ROUTE31_EXPERT_QUALIFIED
	msgbox Route31_Expert_Text_2
	trainerbattle_no_intro TRAINER_ROUTE_31_EXPERT, Route31_Expert_Text_3
	createfieldmugshot MUGSHOT_COOLTRAINER_M
	msgbox Route31_Expert_Text_4
	giveitem ITEM_AIR_BALLOON
	setflag FLAG_ROUTE31_EXPERT
	addvar VAR_ROUTE_EXPERTS_DEFEATED, 1
	special Achievement_CheckAll
	createfieldmugshot MUGSHOT_COOLTRAINER_M
	msgbox Route31_Expert_Text_0
	goto Route31_Expert_4

Route31_Expert_8:
	checktrainerflag TRAINER_MIKEY
	goto_if 1, Route31_Expert_12
	goto Route31_Expert_4

Route31_Expert_9:
	checktrainerflag TRAINER_JOEY
	goto_if 1, Route31_Expert_8
	goto Route31_Expert_4

Route31_Expert_12:
	checktrainerflag TRAINER_DON
	goto_if 1, Route31_Expert_5
	goto Route31_Expert_4


Route31_Expert_Text_0:
	.string "Air Balloon lets a Pokémon avoid \n"
	.string "Ground-type moves until it \l"
	.string "takes a hit.\p"
	.string "It might prove useful in the \n"
	.string "coming battles.\p"
	.string "Held items similar to this can\n"
	.string "be activated once per battle.\p"
	.string "They will be restored after the\n"
	.string "battle is over.$"

Route31_Expert_Text_1:
	.string "I'm what they call a route expert. \p"
	.string "If you manage to beat every trainer on \n"
	.string "Route 30 and 31, come find me again \l"
	.string "and we will have a battle.\p"
	.string "I'll make it worth your while,\n"
	.string "if you manage to win.$"

Route31_Expert_Text_2:
	.string "Oh, you have indeed defeated \n"
	.string "all the trainers on this route.\p"
	.string "I will battle you as promised.$"

Route31_Expert_Text_3:
	.string "Popped off...$"

Route31_Expert_Text_4:
	.string "You are better than I had assumed. \p"
	.string "Take this for your victory.$"

Route31_Text_BijuuSpotted:
	.string "Those ears... Bijuu!\p"
	.string "She looks at both of you,\n"
	.string "then trots up the path.$"

Route31_Text_BijuuRun1:
	.string "Bijuu looks back. Are both\n"
	.string "her people following?\p"
	.string "Apparently this reunion\n"
	.string "requires a little walk.$"

Route31_Text_BijuuRun2:
	.string "You catch up. Bijuu moves\n"
	.string "just a little farther.\p"
	.string "Riko has opinions about\n"
	.string "who is leading this trip.$"

Route31_Text_BijuuRun3:
	.string "Bijuu stops at last.\n"
	.string "Both her people made it.$"

Route31_Movement_BijuuRun1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end


Route31_Movement_BijuuRun2:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end
