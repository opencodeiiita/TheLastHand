# Cards

## Purpose

Cards give players special abilities that help them strengthen their defences in the game.  Regular cards are offered after clearing a wave, while Joker cards are offered after completing a level. 

## Key Files

The key files are card.hpp, card.cpp, card_system.hpp and card_system.cpp.

card.hpp stores the card structure and properties of the card.

card.cpp loads and validates cards

card_system.hpp declares card management functions like PickCard, PickJoker and ReplaceJoker

card_system.cpp implements the card selection and its effects

## Key Types and Functions

Key Types are:
CardDef- It stores card's name, id, description, weight and effects

Effect- It describes an individual action of the card

Functions are:

- LoadCardFile() — Reads a card from a JSON file.
- ValidateCards() — Checks whether cards follow the game's rules.
- OfferCards() — Selects cards to offer to the player.
- PickCard() — Handles the player's card selection.
- ApplyEffect() — Applies a card's effect.
- RevertEffect() — Reverses an applicable effect.

## How It Fits

When the player plays the game and completes a wave or a level, the game.cpp calls OfferCards() to let the player use cards. Then PickCard() lets the player select a card and ApplyEffect() applies the effect of the chosen card. If a card involves a tower, ChooseTower() handles it. Joker cards are handled using PickJoker().FinishReward() looks after the rewards that player might have got.


## Gotchas

Gotchas are important rules or mistakes that can cause unexpected problem in the game
- Card weight: Must be between 1 and 10.
- Effect limit: A card can contain only 1–4 effects

## Try It

ctest --test-dir build -R "card_pick_test|card_system_test" --output-on-failure

Results are:
- card_pick_test — Passed
- card_system_test — Passed
- 100% tests passed, 0 tests failed out of 2.
- Total test time — 2.07 seconds.