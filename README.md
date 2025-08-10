# Rock Paper Scissors with 101 Gestures

## Introduction

Rock Paper Scissors Lizard Spock (which I will refer to as RPSLS from now on) is an extended version of Rock Paper Scissors, popularised by the TV show ‘The Big Bang Theory’. In this extended version of Rock Paper Scissors, two new gestures are added, which slightly increase the complexity of the game. For this task, RPSLS has been implemented in C and can be played with two humans, a human and a computer, or two computers. This program can be configured to work with up to 101 different gestures.

## Design

The flow of an RPSLS game is simple when broken down into its most basic functions. To start the game, each player picks a gesture. The winner is determined based on the revealed gestures. Writing a C program to implement this game logic is more involved, as it requires taking input from the user and displaying results in the terminal. Appendix A contains the entire C program.
Data Structures
The logical way to track the state of the game is to use a C struct for each player. This struct allows for efficient storage and comparison of player data, such as the number of games won and the gesture chosen. The struct stores the player number, whether the player is a computer player, the player's chosen gesture, and the overall number of games won by that player. The struct is described below.

## Functions

### checkInRange

This is a helper function that checks whether an integer lies within given bounds. It returns a 1 when the value is between low and high, inclusive. Otherwise, it returns 0. This function is used to validate user input. I manually tested this function, inputting multiple different values for low and high, and it returned the correct value every time.

### getGameMode

This function prompts the user for input to determine which players, if any, will be controlled by the computer. The user input is validated using the checkInRange function. The return value is the number of computer players, which could be 0, 1 or 2. I tested this function with valid integers and boundary cases. The function behaved as expected when a 0, 1 or 2 was input. I also tested -1, 3, 1.4, and 6.3, where the program prompted the user once more for a valid number.

### getNumGestures

This function is part of the extension program and prompts the user to enter the number of gestures they wish to play with. Valid inputs are 3, 5, 7, 9, 11 and 101. The checkInRange function is used to validate the user input, and then the number of gestures is returned to the main function. I manually tested this function, inputting both valid and invalid integers. Invalid integers resulted in being prompted for input again.

### setComputerPlayer

This simple function sets a flag in the Player struct denoting that this player is to be controlled by the computer, if the user chose that option when selecting the game mode. I tested this function by using the debugger to inspect the isComputer integer in the player struct after it was set.

### getGesture

The getGesture function has two parameters. The first is a pointer to a Player struct, and the second is the number of gestures we are playing the game with. If the player is a computer player, a random gesture is chosen. If the player is a human player, the user is prompted to pick a gesture by entering a number lower than the number of gestures being played with. Once a valid gesture is chosen (validated by checkInRange), the user is asked to confirm their selection and is presented with the name of the selected gesture. I tested this function by running the program and picking gestures. When an invalid gesture was picked, I was prompted to try again and input a valid gesture.

### displayGesture

This function prints the user's or computer's confirmed gesture to the terminal, using the gestureToString function to display the name of the gesture. To test this function, I passed in each gesture and made sure it printed the correct gesture number and string.

### gestureToString

The gestureToString function returns a pointer to the name of a given gesture. To do this, the gesture names are hard-coded as static char arrays in a specific order. I will explain why the order of the strings matters in the extension part of this report. I utilised a switch statement to determine which string array to use, based on the number of gestures being played with. The switch statement has a default of returning “Unknown”. To test this function, I used a for loop to pass in each gesture and print the return value. “Unknown” was never printed.

### calculateResult

I will review this function in the extension section of the report, as the result is calculated using mathematical operations.

### displayWinner

This function takes a pointer to a player and prints the number of the winning player. If the winning player is a computer player, the output will reflect that. To test this function, I passed a computer player and a human player. Both tests resulted in the expected outcome.

### displayScore

The displayScore function simply presents the score at the end of the round. It displays the current score using the player’s number of wins. To test this, I passed it players that had differing scores. It output the correct score of each player.

### endGame

The endGame function is the last to run and will compare each player's score accumulated over all rounds. It will display the final score and final winner, differentiating between computer players and human players.

### testAllResults

I will review this function in the extension section, as it is related to the mathematical calculation of winning gestures.

## Playing with 101 Gestures

Hard-coding the winning gesture among 101 options would be far too inefficient, both in terms of code length and the time required to write it. Thus, a mathematical solution is necessary. For that reason, I will cover both extension tasks in this section.

Suppose you are given a Rock Paper Scissors game with N possible gestures. If you arrange all the gestures in an order, such that each gesture beats the next N/2 gestures, it is possible to determine a winner using the difference between two chosen gestures. For example, Appendix B illustrates how gestures should be arranged for N = 7 (the arrow points away from the winning gesture). If we assign a number to each gesture (starting from 0 to N-1), then select two gestures, you can find the difference between those two numbers to determine which gesture won. If the difference is less than or equal to N/2, gesture one wins; otherwise, gesture two wins.

Let’s use N = 7 as an example. Player one has chosen fire (gesture number 1), and player two has chosen sponge (gesture number 3). The difference between these gestures is 3-1, which is 2 (this is showing that player two’s selected gesture is two gestures away from player one’s selected gesture). Half of 7 is 3 (we ignore anything after the decimal point). 2 is less than or equal to 3. Therefore, player one wins with fire.

Putting this into an equation and an if statement, we get:

``` C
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

```

I have just explained how the calculateResult function works; however, I also add the number of gestures and then take the modulus of the result to ensure the difference is a positive number.

Using this function, a game of any N gestures can be played, as long as N is odd.
