#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROUNDS 4
#define TESTING 0
#define TESTING_NUM_GESTURES 101

typedef struct Player
{
  int isComputer;
  int playerNumber;
  int gesture;
  int gamesWon;
} Player;

int checkInRange(int value, int low, int high);
int getGameMode();
int getNumGestures();
void setComputerPlayer(Player *player1, Player *player2, int gameMode);
int getGesture(Player *player, int numGestures);
void displayGesture(Player *player, int numGestures);
char *gestureToString(int gesture, int numGestures);
int calculateResult(Player *player1, Player *player2, int numGestures);
void displayWinner(Player *winner);
void displayScore(Player *player1, Player *player2, int roundNumber);
void endGame(Player *player1, Player *player2);

void testAllResults(int numGestures);

// Display the overall winner and end the game.
void endGame(Player *player1, Player *player2)
{
  printf("Game over!\n");

  if (player1->gamesWon == player2->gamesWon)
  {
    printf("It's a tie!\n");
  }
  else if (player1->gamesWon > player2->gamesWon)
  {
    if (player1->isComputer)
    {
      printf("Computer player %d wins!\n", player1->playerNumber);
    }
    else
    {
      printf("Player %d wins!\n", player1->playerNumber);
    }
  }
  else if (player2->gamesWon > player1->gamesWon)
  {
    if (player2->isComputer)
    {
      printf("Computer player %d wins!\n", player2->playerNumber);
    }
    else
    {
      printf("Player %d wins!\n", player2->playerNumber);
    }
  }
}

// Displays the overall score with round number.
void displayScore(Player *player1, Player *player2, int roundNumber)
{
  printf("Round %d: %d to %d\n\n", roundNumber, player1->gamesWon, player2->gamesWon);
}

// Prints the player number that wins.
void displayWinner(Player *winner)
{
  if (winner->isComputer)
  {
    printf("Computer player %d wins!\n", winner->playerNumber);
  }
  else
  {
    printf("Player %d wins!\n", winner->playerNumber);
  }
}

// Calculates the result of the round. Returns the player number that won. Returns 0 for a tie.
int calculateResult(Player *player1, Player *player2, int numGestures)
{
  int diff = (player2->gesture - player1->gesture + numGestures) % numGestures;

  if (diff == 0)
  {
    printf("Tie\n");
    return 0;
  }
  else if (diff > 0 && diff <= numGestures / 2)
  {
    displayWinner(player1);
    player1->gamesWon++;
    return player1->playerNumber;
  }
  else if (diff < numGestures && diff > numGestures / 2)
  {
    displayWinner(player2);
    player2->gamesWon++;
    return player2->playerNumber;
  }
  else
  {
    printf("Error calculating result\n");
  }
}

// Displays the chosen gesture as an int and string for a player.
void displayGesture(Player *player, int numGestures)
{
  if (player->isComputer)
  {
    printf("Computer player %d chose: %d (%s)\n", player->playerNumber, player->gesture, gestureToString(player->gesture, numGestures));
  }
  else
  {
    printf("Player %d chose: %d (%s)\n", player->playerNumber, player->gesture, gestureToString(player->gesture, numGestures));
  }
}

// Prompts the player (or computer) for a valid gesture. Returns gesture int.
int getGesture(Player *player, int numGestures)
{
  if (player->isComputer)
  {
    player->gesture = rand() % numGestures;
  }
  else
  {
    int gesture = -1;
    while (!checkInRange(gesture, 0, numGestures - 1))
    {
      printf("Player %d, enter your gesture (0 - %d).\n-> ", player->playerNumber, numGestures - 1);
      scanf(" %d", &gesture);
    }
    player->gesture = gesture;
    int confirm = -1;
    printf("You chose %s. Input 1 to confirm or 0 to change your gesture.\n-> ", gestureToString(gesture, numGestures));
    while (!checkInRange(confirm, 0, 1))
    {
      scanf(" %d", &confirm);
    }
    if (confirm == 0)
    {
      getGesture(player, numGestures);
    }
  }
  return player->gesture;
}

// Sets the computer player flag depending on the game mode.
void setComputerPlayer(Player *player1, Player *player2, int gameMode)
{
  switch (gameMode)
  {
  case 0:
    break;
  case 1:
    player2->isComputer = 1;
    break;
  case 2:
    player1->isComputer = 1;
    player2->isComputer = 1;
    break;
  default:
    printf("Error setting computer players");
    break;
  }
}

// Prompt the player for the number of gestures they would like to play with (inclusive of 0).
int getNumGestures()
{
  int result = 0;
  while (result != 3 && result != 7 && result != 5 && result != 9 && result != 11 && result != 101)
  {
    printf("How many gestures would you like to play with?\n(3, 5, 7, 9, 11 or 101)\n-> ");
    scanf(" %d", &result);
  }
  return result;
}

// Determine how many humans are playing the game.
int getGameMode()
{
  int result = -1;
  while (!checkInRange(result, 0, 2))
  {
    printf("How would you like to play?\n 0: Human vs Human\n 1: Human vs CPU\n 2: CPU vs CPU\n-> ");
    scanf(" %d", &result);
  }
  return result;
}

// Check an integer is in range. Return 1 if in range, 0 if not. All values inclusive.
int checkInRange(int value, int low, int high)
{
  int result = 0;
  if (value >= low && value <= high)
  {
    result = 1;
  }
  return result;
}

int main(int argc, char *argv[])
{
  if (TESTING)
  {
    testAllResults(TESTING_NUM_GESTURES);
    return 0;
  }
  srand(time(NULL));
  Player player1 = (Player){0, 1, -1, 0};
  Player player2 = (Player){0, 2, -1, 0};
  int round = 1;
  int gameMode = getGameMode(); // 0 HvH, 1 HvC, 2 CvC
  setComputerPlayer(&player1, &player2, gameMode);
  int numGestures = getNumGestures();

  while (round <= ROUNDS)
  {
    getGesture(&player1, numGestures);
    getGesture(&player2, numGestures);

    displayGesture(&player1, numGestures);
    displayGesture(&player2, numGestures);

    calculateResult(&player1, &player2, numGestures);
    displayScore(&player1, &player2, round);
    round++;
  }

  endGame(&player1, &player2);
}

void testAllResults(int numGestures)
{
  int winnerArray[TESTING_NUM_GESTURES]; // Array storing player that should win the round.
  winnerArray[0] = 0;
  for (int i = 1; i < numGestures; i++) // Insert values into array.
  {
    if (i <= ((int)numGestures / 2)) // Pattern is 0 1 2 or 0 1 1 2 2 or 0 1 1 1 2 2 2 etc depending on the number of gestures.
    {
      winnerArray[i] = 1;
    }
    else
    {
      winnerArray[i] = 2;
    }
  }
  for (int p1gesture = 0; p1gesture < numGestures; p1gesture++)
  {
    Player player1 = (Player){0, 1, p1gesture, 0};
    for (int p2gesture = 0; p2gesture < numGestures; p2gesture++)
    {
      Player player2 = (Player){0, 2, p2gesture, 0};
      displayGesture(&player1, numGestures);
      displayGesture(&player2, numGestures);
      if (calculateResult(&player1, &player2, numGestures) == winnerArray[p2gesture]) // Using p2gesture as a counter, I should rename it.
      {
        printf("^---------PASSED---------^\n");
      }
      else
      {
        printf("^---------FAILED---------^\n");
      }
    }
    int temp = winnerArray[numGestures - 1];
    for (int i = numGestures; i > 0; i--) // Shift the array up, moving the last index to the front.
    {
      winnerArray[i] = winnerArray[i - 1];
    }
    winnerArray[0] = temp;
  }
}

// Converts a gesture integer to a string.
char *gestureToString(int gesture, int numGestures)
{
  if (gesture >= 0 && gesture < numGestures)
  {
    switch (numGestures)
    {
    case 3:
      static char *gestures3[] = {"ROCK", "SCISSORS", "PAPER"};
      return gestures3[gesture];
      break;
    case 5:
      static char *gestures5[] = {"ROCK", "SCISSORS", "LIZARD", "PAPER", "SPOCK"};
      return gestures5[gesture];
      break;
    case 7:
      static char *gestures7[] = {"ROCK", "FIRE", "SCISSORS", "SPONGE", "PAPER", "AIR", "WATER"};
      return gestures7[gesture];
      break;
    case 9:
      static char *gestures9[] = {"ROCK", "FIRE", "SCISSORS", "HUMAN", "SPONGE", "PAPER", "AIR", "WATER", "GUN"};
      return gestures9[gesture];
      break;
    case 11:
      static char *gestures11[] = {"ROCK", "FIRE", "SCISSORS", "HUMAN", "WOLF", "SPONGE", "PAPER", "AIR", "WATER", "DEVIL", "GUN"};
      return gestures11[gesture];
      break;
    case 101:
      static char *gestures101[] = {"DYNAMITE",
                                    "TORNADO",
                                    "QUICKSAND",
                                    "PIT",
                                    "CHAIN",
                                    "GUN",
                                    "LAW",
                                    "WHIP",
                                    "SWORD",
                                    "ROCK",
                                    "DEATH",
                                    "WALL",
                                    "SUN",
                                    "CAMERA",
                                    "FIRE",
                                    "CHAINSAW",
                                    "SCHOOL",
                                    "SCISSORS",
                                    "POISON",
                                    "CAGE",
                                    "AXE",
                                    "PEACE",
                                    "COMPUTER",
                                    "CASTLE",
                                    "SNAKE",
                                    "BLOOD",
                                    "PORCUPINE",
                                    "VULTURE",
                                    "MONKEY",
                                    "KING",
                                    "QUEEN",
                                    "PRINCE",
                                    "PRINCESS",
                                    "POLICE",
                                    "WOMAN",
                                    "BABY",
                                    "MAN",
                                    "HOME",
                                    "TRAIN",
                                    "CAR",
                                    "NOISE",
                                    "BICYCLE",
                                    "TREE",
                                    "TURNIP",
                                    "DUCK",
                                    "WOLF",
                                    "CAT",
                                    "BIRD",
                                    "FISH",
                                    "SPIDER",
                                    "COCKROACH",
                                    "BRAIN",
                                    "COMMUNITY",
                                    "CROSS",
                                    "MONEY",
                                    "VAMPIRE",
                                    "SPONGE",
                                    "CHURCH",
                                    "BUTTER",
                                    "BOOK",
                                    "PAPER",
                                    "CLOUD",
                                    "AIRPLANE",
                                    "MOON",
                                    "GRASS",
                                    "FILM",
                                    "TOILET",
                                    "AIR",
                                    "PLANET",
                                    "GUITAR",
                                    "BOWL",
                                    "CUP",
                                    "BEER",
                                    "RAIN",
                                    "WATER",
                                    "TV",
                                    "RAINBOW",
                                    "UFO",
                                    "ALIEN",
                                    "PRAYER",
                                    "MOUNTAIN",
                                    "SATAN",
                                    "DRAGON",
                                    "DIAMOND",
                                    "PLATINUM",
                                    "GOLD",
                                    "DEVIL",
                                    "FENCE",
                                    "VIDEO GAME",
                                    "MATH",
                                    "ROBOT",
                                    "HEART",
                                    "ELECTRICITY",
                                    "LIGHTNING",
                                    "MEDUSA",
                                    "POWER",
                                    "LASER",
                                    "NUKE",
                                    "SKY",
                                    "TANK",
                                    "HELICOPTER"};
      return gestures101[gesture];
      break;
    }
  }
  return "Unknown";
}