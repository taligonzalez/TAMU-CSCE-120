#include<iostream>
#include<string>
#include<sstream>
#include<fstream>
#include "Game.h"
using std::string, std::vector;
using std::ifstream, std::stringstream;

// delete this
using std::cout, std::endl;

Game::Game(): players({}), suits({}), ranks({}), 
    deck({}), drawPile({}), discardPile({}) {}

void Game::loadDeckFromFile(string filename){
    // TODO: initialize suits, ranks, deck, and drawPile from the given file

    ifstream file(filename);

    if (!file.is_open())
    {
        throw std::runtime_error("(GAME) LOAD_DECK: CAN'T OPEN FILE");
    }

    // FIRST LINE
    string suitsline;
    getline(file, suitsline);
    if (suitsline.find_last_of(" ") == suitsline.size()-1)
    {
        suitsline.erase(suitsline.size()-1,1);
    }

    stringstream suitstream;
    suitstream << suitsline;

    string suit;
    while (!suitstream.eof())
    {
        suitstream >> suit;
        suits.push_back(suit);
    }

    // SECOND LINE
    string ranksline;
    getline(file, ranksline);
    if (ranksline.find_last_of(" ") == ranksline.size()-1)
    {
        ranksline.erase(ranksline.size()-1,1);
    }
    //cout << ranksline << endl;

    stringstream rankstream;
    rankstream << ranksline;

    string rank;
    while (!rankstream.eof())
    {
        rankstream >> rank;
        ranks.push_back(rank);
    }

    // CARDS
    try
    {
        string cardline;

        while (!file.eof())
        {
            stringstream cardstream;
            getline(file, cardline);
            cardstream << cardline;

            string cardrank = "";
            string cardsuit = "";
            string extra = "";

            cardstream >> cardrank >> cardsuit >> extra;

            if ((cardrank == "") || (cardsuit == "") || (extra != ""))
            {
                throw std::runtime_error("(GAME) LOAD_DECK: MISSING/EXTRA INFO ON CARD LINE");
            }

            if ((ranksline.find(cardrank) == string::npos) || (suitsline.find(cardsuit) == string::npos))
            {
                throw std::runtime_error("(GAME) RANK/SUIT NOT LISTED"); 
            }

            Card* card_line = new Card(cardrank, cardsuit);
            deck.push_back(card_line);
        }
    }
    catch(std::invalid_argument& e)
    {
        throw std::runtime_error("(GAME) LOAD_DECK: CARD CONSTRUCTER FAILED");
    }

    int drawindex = deck.size()-1;
    for (unsigned int i = 0; i < deck.size(); i++)
    {
        drawPile.push_back(deck.at(drawindex));
        drawindex--;
    }
}

void Game::addPlayer(bool isAI){
    // TODO: add a new player to the game

    Player* newplayer = new Player(isAI);
    players.push_back(newplayer);
}

void Game::drawCard(Player* p){
    if (drawPile.size() == 0) 
    {
        if (discardPile.size() == 1)
        {
            throw std::runtime_error("(GAME) DRAW_CARD: DISCARD PILE SIZE IS 1");
        }

        if (discardPile.size() >= 2)
        {
            cout << "Draw pile, empty, flipping the discard pile." << endl;

            // top card (last played)
            Card* top_card = discardPile.at(0);
            //cout << top_card->getRank() << " " << top_card->getSuit() << endl;
            discardPile.erase(discardPile.begin());


            unsigned int discardpile_size = discardPile.size();

            for (unsigned int i = 0; i < discardpile_size; i++)
            {
                drawPile.push_back(discardPile.back());
                discardPile.pop_back();
            }
            drawPile.push_back(top_card);

            //cout << discardPile.size() << endl;
            discardPile.push_back(drawPile.at(0));
            drawPile.erase(drawPile.begin());
        }
    }
    
    p->addToHand(drawPile.back());
    drawPile.pop_back();
}

Card* Game::deal(int numCards){
    // TODO: Flip the top card of the draw pile to be the initial discard
    // then deal numCards many cards to each player

    discardPile = {drawPile.back()};
    Card* firstcard = drawPile.back();
    drawPile.pop_back();

    for (int i = 0; i < numCards; i++)
    {
        for (unsigned int j = 0; j < players.size(); j++)
        {
            drawCard(players.at(j));
        }
    }

    return firstcard;
}

string Game::mostPlayedSuit(){
    // TODO: Return the suit which has been played the most times
    // if there is a tie, choose any of the tied suits

    string winningsuit = suits.at(0);
    vector<int> totals = {};

    for (unsigned int i = 0; i < suits.size(); i++)
    {
        int suitcount = 0;
        for (unsigned int j = 0; j < deck.size(); j++)
        {
            if (deck.at(j)->getSuit() == suits.at(i))
            {
                suitcount += deck.at(j)->getTimesPlayed();
            }
        }
        totals.push_back(suitcount);
        // cout << suits.at(i) << " total: " << totals.at(i) << endl;
    }

    int max = totals.at(0);
    for (unsigned int i = 1; i < totals.size(); i++)
    {
        if (max < totals.at(i))
        {
            max = totals.at(i);
            winningsuit = suits.at(i);
        }
    }
    // cout << "WINNING SUIT: " << winningsuit << endl;
    return winningsuit;
}

int Game::runGame(){
    // TODO: Run the game and return the number of the winning player

    bool gameend = false;
    int numwinners = 0;
    unsigned int winner = 0;
    string lastrank = discardPile.back()->getRank();
    string lastsuit = discardPile.back()->getSuit();
    unsigned int playercantdraw = 0;

    try
    {
        while (!gameend)
        {
            for (unsigned int i = 0; i < players.size(); i++)
            {
                // need i for catch message
                playercantdraw = i;

                cout << "Player " << i << "\'s turn!" << endl;

                // played card
                Card* lastplayedcard = players.at(i)->playCard(suits, lastrank, lastsuit);

                // draw card
                if (lastplayedcard != nullptr) 
                {
                    discardPile.push_back(lastplayedcard);
                    if (lastplayedcard->getRank() == "8")
                    {
                        cout << "Player " << i << " plays ";
                        cout << lastrank  << " " << lastplayedcard->getSuit() << " and changes the suit to ";
                        cout << lastsuit << "." << endl;
                    }
                    else
                    {
                        cout << "Player " << i << " plays ";
                        cout << lastrank << " " << lastsuit << "." << endl;
                    }
                }
                else 
                {
                    drawCard(players.at(i));
                    cout << "Player " << i << " draws a card." << endl;
                }

                // empty hand
                if (players.at(i)->getHandSize() == 0)
                {
                    gameend = true;
                    break;
                }
            }
            if (gameend) break;
        }
    }
    catch(std::runtime_error& e)
    {
        cout << "Player " << playercantdraw << " cannot draw a card." << endl;
        return -1;
    }
    

    for (unsigned int i = 0; i < players.size(); i++)
    {
        if (players.at(i)->getHandSize() == 0)
        {
            numwinners++;
        }
    }
    if (numwinners > 1)
    {
        return -1;
    }


    for (unsigned int i = 0; i < players.size(); i++)
    {
        if (players.at(i)->getHandSize() == 0)
        {
            winner = i;
            break;
        }
    }
    return winner;
}

//Destructor--Deallocates all the dynamic memory we allocated
//You shouldn't touch this
Game::~Game(){
    for (unsigned int i = 0; i < deck.size(); i++){
        delete deck.at(i);
    }
    for (unsigned int i = 0; i < players.size(); i++) {
        delete players.at(i);
    }
}