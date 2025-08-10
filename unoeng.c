#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
Card Specifications The simple UNO deck consists of 54 cards:
Number Cards:
40 cards (0-9 in four colors: red, blue, green, and yellow)
Action Cards:
8 "+2" cards (two in each color)
4 "Reverse" cards (one in each color)
2 "Wild +4" cards (color-independent)
*/

#define DECK_SIZE 54
#define NUM_PLAYERS 4

typedef enum
{
  RED,
  GREEN,
  BLUE,
  YELLOW,
  WILD
} Colour;

typedef enum
{
  NUMBER,
  REVERSE,
  DRAW_TWO,
  WILD_DRAW_FOUR
} CardType;

typedef struct
{
  Colour colour;
  CardType type;
  int number; // Only for CardType == Number, otherwise -1
} Card;

typedef struct Deck
{
  Card cards[DECK_SIZE];
} Deck;

typedef struct Player
{
  int handSize;
  Card cards[DECK_SIZE];
} Player;

typedef struct Game
{
  Player players[NUM_PLAYERS];
  Deck deck;
  int currentPlayerIndex;
  int turnOrder; // 1 for 'left', -1 for 'right'
} Game;

void generateDeck(Card cards[]);
void displayCard(Card card);
void getColorString(Card card, char *colorString, int bufferSize);
void getTypeString(Card card, char *typeString, int bufferSize);
void shuffleDeck(Card cards[]);
void dealToPlayers(Player players[], Card cards[]);

void generateDeck(Card cards[])
{
  int cardIndex = 0;
  for (int colour = RED; colour <= YELLOW; colour++)
  {
    for (int number = 0; number <= 9; number++) // 40 cards (0-9 in four colors: red, blue, green, and yellow)
    {
      cards[cardIndex++] = (Card){colour, NUMBER, number};
    }
    for (int i = 0; i < 2; i++) // 8 "+2" cards (two in each color)
    {
      cards[cardIndex++] = (Card){colour, DRAW_TWO, -1};
    }
    cards[cardIndex++] = (Card){colour, REVERSE, -1};
  }
  for (int i = 0; i < 2; i++) // 2 "Wild +4" cards (color-independent)
  {
    cards[cardIndex++] = (Card){WILD, WILD_DRAW_FOUR, -1};
  }
}

void getColorString(Card card, char *colorString, int bufferSize)
{
  switch (card.colour)
  {
  case RED:
    snprintf(colorString, bufferSize, "%s", "Red");
    break;
  case GREEN:
    snprintf(colorString, bufferSize, "%s", "Green");
    break;
  case BLUE:
    snprintf(colorString, bufferSize, "%s", "Blue");
    break;
  case YELLOW:
    snprintf(colorString, bufferSize, "%s", "Yellow");
    break;
  case WILD:
    snprintf(colorString, bufferSize, "%s", "Wild");
    break;
  default:
    snprintf(colorString, bufferSize, "%s", "Unknown");
    break;
  }
}

void getTypeString(Card card, char *typeString, int bufferSize)
{
  switch (card.type)
  {
  case NUMBER:
    snprintf(typeString, bufferSize, "%s", "Number");
    break;
  case REVERSE:
    snprintf(typeString, bufferSize, "%s", "Reverse");
    break;
  case DRAW_TWO:
    snprintf(typeString, bufferSize, "%s", "Draw Two");
    break;
  case WILD_DRAW_FOUR:
    snprintf(typeString, bufferSize, "%s", "Draw Four");
    break;
  default:
    snprintf(typeString, bufferSize, "%s", "Unknown");
    break;
  }
}

void displayCard(Card card)
{
  char colorString[8];
  char typeString[10];
  getColorString(card, colorString, sizeof(colorString));
  getTypeString(card, typeString, sizeof(typeString));
  if (card.type == NUMBER)
  {
    printf("%s %d\n", colorString, card.number);
  }
  else
  {
    printf("%s %s\n", colorString, typeString);
  }
}

void shuffleDeck(Card cards[])
{
  for (int i = 0; i < DECK_SIZE; i++)
  {
    int j = rand() % DECK_SIZE;
    Card temp = cards[i];
    cards[i] = cards[j];
    cards[j] = temp;
  }
}

void dealToPlayers(Player players[], Card cards[])
{
  Card playersHand[7];
  int cardIndex = 0;
  for (int i = 0; i < NUM_PLAYERS; i++)
  {
    for (int i = 0; i < 7; i++)
    {
      playersHand[i] = cards[cardIndex++];
    }
    players[i] = (Player){
        7, playersHand};
  }
}

int main()
{
  srand(time(NULL));
  // Make the cards
  Card cards[DECK_SIZE];
  // Put the cards in a deck
  generateDeck(cards);
  // Shuffle the deck
  shuffleDeck(cards);
  // Deal the cards to the players
  Player players[NUM_PLAYERS];
  dealToPlayers(players, cards);
  // Start the game

  for (int i = 0; i < DECK_SIZE; i++)
  {
    displayCard(cards[i]);
  }
}