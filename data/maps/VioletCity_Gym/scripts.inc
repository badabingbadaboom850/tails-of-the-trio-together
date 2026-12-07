
VioletCity_Gym_MapScripts::
	.byte 0

VioletCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_VIOLET_GYM, VioletCity_Gym_EventScript_GymGuy2
	msgbox VioletGym_Text_GymGuide_Intro, MSGBOX_DEFAULT
	closemessage
	release
	end
	
VioletCity_Gym_EventScript_GymGuy2::
	msgbox VioletGym_Text_GymGuide_Win, MSGBOX_DEFAULT
	release
	end	

VioletCity_Gym_EventScript_Rod::
	trainerbattle_single TRAINER_ROD VioletGym_Text_BirdKeeperRod_Seen, VioletGym_Text_BirdKeeperRod_Beaten
	msgbox VioletGym_Text_BirdKeeperRod_After, MSGBOX_AUTOCLOSE
	end

VioletCity_Gym_EventScript_Abe::
	trainerbattle_single TRAINER_ABE VioletGym_Text_BirdKeeperAbe_Seen, VioletGym_Text_BirdKeeperAbe_Beaten
	msgbox VioletGym_Text_BirdKeeperAbe_After, MSGBOX_AUTOCLOSE
	end

VioletCity_Gym_EventScript_Falkner::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_VIOLET_GYM, VioletCity_Gym_EventScript_Falkner_Defeated
	msgbox VioletGym_Text_Falkner_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_FALKNER_1, VioletGym_Text_Falkner_WinLoss
	message VioletGym_Text_ReceivedZephyrBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox VioletGym_Text_Falkner_BadgeExplain, MSGBOX_DEFAULT
	setflag FLAG_BADGE01_GET
	special Achievement_CheckAll
	setflag FLAG_DEFEATED_VIOLET_GYM
	addvar VAR_NUM_BADGES, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_ROOST
	call violetExplainTm
	setvar VAR_VIOLET_CITY_STATE, 3
	clearflag FLAG_HIDE_TUESCANY
	setrespawn HEAL_LOCATION_VIOLET_CITY
	closemessage
	release
	end

VioletCity_Gym_EventScript_Falkner_Defeated::
	msgbox VioletGym_Text_Falkner_AfterFight, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletGym_Text_Falkner_Intro:
	.string "Falkner: Welcome, you two.\n"
	.string "And the famous girls!\p"
	.string "Traveling together takes\n"
	.string "patience and trust.\p"
	.string "I test each trainer and\n"
	.string "their own Pokemon team.\p"
	.string "Cheer each other on.\n"
	.string "Then face the sky!$"

VioletGym_Text_Falkner_WinLoss:
	.string "Your girls trusted your\n"
	.string "calls through that match.\p"
	.string "Take your Zephyrbadge!$"

VioletGym_Text_ReceivedZephyrBadge:
	.string "{PLAYER} received Zephyrbadge.$"

VioletGym_Text_Falkner_BadgeExplain:
	.string "Zephyrbadge allows Pokémon to\n"
	.string "use Flash, if they can\l"
	.string "learn it, anytime.\p"
	.string "Here--take this too.$"



VioletGym_Text_Falkner_AfterFight:
	.string "If your partner is still\n"
	.string "battling, cheer them on.\p"
	.string "They earn their own Badge.\n"
	.string "Then meet outside.\p"
	.string "Penny can watch the birds\n"
	.string "while you plan your route.$"

VioletGym_Text_Falkner_Rematch:
	.string "Congratulations on defeating\n"
	.string "the Elite 4!\p"
	.string "I've been training my\n"
	.string "Flying-type Pokémon even harder.\p"
	.string "Think you can take on the power\n"
	.string "of the skies again?\p"
	.string "I trained for your\n"
	.string "teamwork this time. The\p"
	.string "whole trio, and their\n"
	.string "trainer, will have to earn\p"
	.string "the sky again!$"

VioletGym_Text_Falkner_RematchLoss:
	.string "Wow… You beat me again.\p"
	.string "I'm going to train harder to\n"
	.string "become the greatest bird master!\p"
	.string "Still in perfect\n"
	.string "formation. Your girls make\p"
	.string "a fine flock.$"

VioletGym_Text_BirdKeeperRod_Seen:
	.string "Two travelers, one road!\n"
	.string "Show me your own team.$"

VioletGym_Text_BirdKeeperRod_Beaten:
	.string "Gaaah!$"

VioletGym_Text_BirdKeeperRod_After:
	.string "Falkner is just ahead.\n"
	.string "Rest at the Center first\p"
	.string "if you need to. A good\n"
	.string "partner can wait!$"

VioletGym_Text_BirdKeeperAbe_Seen:
	.string "Your partner can cheer.\n"
	.string "Your team takes the test!$"

VioletGym_Text_BirdKeeperAbe_Beaten:
	.string "This can't be true!$"

VioletGym_Text_BirdKeeperAbe_After:
	.string "Well done! Compare notes\n"
	.string "before you face Falkner.$"

VioletGym_Text_GymGuide_Intro:
	.string "Welcome, you two! Each\n"
	.string "trainer earns a Badge.\p"
	.string "Falkner has three birds.\n"
	.string "His ace holds an Oran\p"
	.string "Berry and knows Mud-Slap.\n"
	.string "Expect a little healing\p"
	.string "and lowered accuracy.\n"
	.string "Electric or Rock moves\p"
	.string "help, but healthy teams\n"
	.string "and good switches help.\p"
	.string "Visit the Pokemon Academy\n"
	.string "if you want more advice.$"

VioletGym_Text_GymGuide_Win:
	.string "A Badge for your own\n"
	.string "record, a memory for two.\p"
	.string "Meet outside when your\n"
	.string "partner is ready!$"

VioletCity_Gym_EventScript_Statue::
	lock
	goto_if_set FLAG_DEFEATED_VIOLET_GYM, VioletCity_Gym_EventScript_Statue2
	msgbox VioletCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Gym_EventScript_Statue2::
	msgbox VioletCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Gym_Text_GymStatue:
	.string "Violet City Pokémon Gym$"

VioletCity_Gym_Text_GymStatueCertified:
	.string "Violet City Pokémon Gym\p"
	.string "Falkner's Certified Trainers:\n"
	.string "{PLAYER}$"

violetExplainTm::
	msgbox violetExplainTm_Text_0
	return


violetExplainTm_Text_0:
	.string "Pokémon can learn new moves with TMs.\p"
	.string "This one contains Roost, which restores\n"
	.string "HP to Flying-type Pokémon.\p"
	.string "You may use it as many times as you\n"
	.string "want.\p"
	.string "Your next stop should be Azalea Town.\n"
	.string "Good luck.$"
