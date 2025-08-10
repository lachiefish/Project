#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROUNDS 4
#define NUM_GESTURES 5

typedef struct Player
{
  int isComputer;
  int playerNumber;
  int gesture;
  int gamesWon;
} Player;

int checkInRange(int value, int low, int high);
int getGameMode();
void setComputerPlayer(Player *player1, Player *player2, int gameMode);
int getGesture(Player *player);
void displayGesture(Player *player);
char *gestureToString(int gesture);
int calculateResult(Player *player1, Player *player2);
void displayWinner(Player *winner);
void displayScore(Player *player1, Player *player2, int roundNumber);
void endGame(Player *player1, Player *player2);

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
int calculateResult(Player *player1, Player *player2)
{
  int diff = (player2->gesture - player1->gesture + NUM_GESTURES) % NUM_GESTURES;

  if (diff == 0)
  {
    printf("Tie\n");
    return 0;
  }
  else if (diff > 0 && diff <= NUM_GESTURES / 2)
  {
    displayWinner(player1);
    player1->gamesWon++;
    return player1->playerNumber;
  }
  else if (diff < NUM_GESTURES && diff > NUM_GESTURES / 2)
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

// Converts a gesture integer to a string.
char *gestureToString(int gesture)
{
  static char *gestures[] = {"ROCK", "SCISSORS", "LIZARD", "PAPER", "SPOCK"};
  if (gesture >= 0 && gesture < 5)
  {
    return gestures[gesture];
  }
  else
  {
    return "Unknown";
  }
}

// Displays the chosen gesture as an int and string for a player.
void displayGesture(Player *player)
{
  if (player->isComputer)
  {
    printf("Computer player %d chose: %d (%s)\n", player->playerNumber, player->gesture, gestureToString(player->gesture));
  }
  else
  {
    printf("Player %d chose: %d (%s)\n", player->playerNumber, player->gesture, gestureToString(player->gesture));
  }
}

// Prompts the player (or computer) for a valid gesture. Returns gesture int.
int getGesture(Player *player)
{
  if (player->isComputer)
  {
    player->gesture = rand() % NUM_GESTURES;
  }
  else
  {
    int gesture = -1;
    while (!checkInRange(gesture, 0, NUM_GESTURES - 1))
    {
      printf("Player %d, enter your gesture.\n 0: Rock\n 1: Paper\n 2: Scissors\n 3: Lizard\n 4: Spock\n-> ", player->playerNumber);
      scanf(" %d", &gesture);
    }
    player->gesture = gesture;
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

int main()
{
  srand(time(NULL));
  Player player1 = (Player){0, 1, -1, 0};
  Player player2 = (Player){0, 2, -1, 0};
  int round = 1;
  int gameMode = getGameMode(); // 0 HvH, 1 HvC, 2 CvC
  setComputerPlayer(&player1, &player2, gameMode);

  while (round <= ROUNDS)
  {
    getGesture(&player1);
    getGesture(&player2);

    displayGesture(&player1);
    displayGesture(&player2);

    calculateResult(&player1, &player2);
    displayScore(&player1, &player2, round);
    round++;
  }

  endGame(&player1, &player2);
}