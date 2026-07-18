#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "clsUtil.h" // استدعاء مكتبة الأدوات للأرقام العشوائية

using namespace std;

class clsStonePaperScissors
{
private:
    enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
    enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

    struct stRoundInfo
    {
        short RoundNumber = 0;
        enGameChoice Player1Choice;
        enGameChoice ComputerChoice;
        enWinner Winner;
        string WinnerName;
    };

    struct stGameResults
    {
        short GameRounds = 0;
        short Player1WinTimes = 0;
        short ComputerWinTimes = 0;
        short DrawTimes = 0;
        enWinner GameWinner;
        string WinnerName = "";
    };

    static enGameChoice _GetComputerChoice()
    {
        return (enGameChoice)clsUtil::RandomNumber(1, 3);
    }

    static enWinner _WhoWonTheRound(stRoundInfo RoundInfo)
    {
        if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
            return enWinner::Draw;

        switch (RoundInfo.Player1Choice)
        {
        case enGameChoice::Stone:
            return (RoundInfo.ComputerChoice == enGameChoice::Paper) ? enWinner::Computer : enWinner::Player1;
        case enGameChoice::Paper:
            return (RoundInfo.ComputerChoice == enGameChoice::Scissors) ? enWinner::Computer : enWinner::Player1;
        case enGameChoice::Scissors:
            return (RoundInfo.ComputerChoice == enGameChoice::Stone) ? enWinner::Computer : enWinner::Player1;
        }
        return enWinner::Draw;
    }

    static string _ChoiceName(enGameChoice Choice)
    {
        string arrGameChoices[3] = { "Stone", "Paper", "Scissors" };
        return arrGameChoices[Choice - 1];
    }

    static string _WinnerName(enWinner Winner)
    {
        string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };
        return arrWinnerName[Winner - 1];
    }

    static enGameChoice _ReadPlayer1Choice()
    {
        short Choice;
        do
        {
            cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
            cin >> Choice;
        } while (Choice < 1 || Choice > 3);
        return (enGameChoice)Choice;
    }

    static void _PrintRoundResults(stRoundInfo RoundInfo)
    {
        cout << "\n____________ Round [" << RoundInfo.RoundNumber << "] ____________\n\n";
        cout << "Player1 Choice : " << _ChoiceName(RoundInfo.Player1Choice) << endl;
        cout << "Computer Choice: " << _ChoiceName(RoundInfo.ComputerChoice) << endl;
        cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
        cout << "__________________________________\n" << endl;
    }

    static enWinner _WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
    {
        if (PlayerWinTimes > ComputerWinTimes) return enWinner::Player1;
        else if (ComputerWinTimes > PlayerWinTimes) return enWinner::Computer;
        else return enWinner::Draw;
    }

    static stGameResults _PlayGame(short HowManyRounds)
    {
        stRoundInfo RoundInfo;
        short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

        for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
        {
            cout << "\nRound [" << GameRound << "] begins:\n";
            RoundInfo.RoundNumber = GameRound;
            RoundInfo.Player1Choice = _ReadPlayer1Choice();
            RoundInfo.ComputerChoice = _GetComputerChoice();
            RoundInfo.Winner = _WhoWonTheRound(RoundInfo);
            RoundInfo.WinnerName = _WinnerName(RoundInfo.Winner);

            if (RoundInfo.Winner == enWinner::Player1) Player1WinTimes++;
            else if (RoundInfo.Winner == enWinner::Computer) ComputerWinTimes++;
            else DrawTimes++;

            _PrintRoundResults(RoundInfo);
        }

        stGameResults FinalResults;
        FinalResults.GameRounds = HowManyRounds;
        FinalResults.Player1WinTimes = Player1WinTimes;
        FinalResults.ComputerWinTimes = ComputerWinTimes;
        FinalResults.DrawTimes = DrawTimes;
        FinalResults.GameWinner = _WhoWonTheGame(Player1WinTimes, ComputerWinTimes);
        FinalResults.WinnerName = _WinnerName(FinalResults.GameWinner);

        return FinalResults;
    }

    static short _ReadHowManyRounds()
    {
        short Rounds = 1;
        do {
            cout << "How many Rounds do you want to play (1 to 10)? ";
            cin >> Rounds;
        } while (Rounds < 1 || Rounds > 10);
        return Rounds;
    }

public:
     static void StartGame()
    {
        char PlayAgain = 'Y';
        do
        {
            system("cls");
            short Rounds = _ReadHowManyRounds();
            stGameResults GameResults = _PlayGame(Rounds);

            cout << "\n==================================\n";
            cout << " G A M E   O V E R \n";
            cout << "==================================\n";
            cout << "Game Rounds        : " << GameResults.GameRounds << endl;
            cout << "Player1 Win Times  : " << GameResults.Player1WinTimes << endl;
            cout << "Computer Win Times : " << GameResults.ComputerWinTimes << endl;
            cout << "Draw Times         : " << GameResults.DrawTimes << endl;
            cout << "Game Winner        : " << GameResults.WinnerName << endl;
            cout << "==================================\n";

            cout << "\nDo you want to play again? (Y/N): ";
            cin >> PlayAgain;
        } while (PlayAgain == 'Y' || PlayAgain == 'y');
    }
};
