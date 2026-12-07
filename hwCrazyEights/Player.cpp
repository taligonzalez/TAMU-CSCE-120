#include<iostream>
#include<sstream>
#include "Player.h"
using std::vector, std::string, std::size_t;
using std::stringstream;
using std::cout, std::endl, std::cin;


Player::Player(bool isAI): isAI(isAI), hand() {}

void Player::addToHand(Card* c){
    // TODO: Add the card c to the player's hand
    hand.push_back(c);
}

size_t Player::getHandSize(){
    // TODO: Implement getter
    size_t handsize = hand.size();
    return handsize;
}

std::string Player::getHandString(){
    // TODO: Implement getter
    string handstring;
    stringstream handstream;
    for (unsigned int i = 0; i < hand.size(); i++)
    {
        string rank_i = hand.at(i)->getRank();
        string suit_i = hand.at(i)->getSuit();

        handstream << rank_i << " " << suit_i;

        if (hand.size() == 1 || i == hand.size()-1) break;
        else handstream << ", ";
    }

    getline(handstream, handstring);
    
    return handstring;
}

Card* Player::playCard(vector<string> const& suits, string& currentRank, string& currentSuit){
    // TODO: Choose a card to play and return the chosen card. Update currentRank and currentSuit.
    
    //human
    if (!isAI)
    {
        cout << "Your hand contains: " << getHandString() << endl;
        cout << "The next card played must be a " << currentRank << " or " << currentSuit << endl;
        cout << "What would you like to play? (enter \"draw card\" to draw a card)" << endl;

        string cardrank;
        string cardsuit;
        cin >> cardrank >> cardsuit;
        
        bool validcard = false;
        bool inhand = false;

        while (!validcard)
        {
            validcard = false;
            inhand = false;
            if (cardrank == "draw" && cardsuit == "card")
            {
                return nullptr;
            }

            for(unsigned int i = 0; i < hand.size(); i++)
            {
                string rank_i = hand.at(i)->getRank();
                string suit_i = hand.at(i)->getSuit();

                // check if string input is in hand
                if ((cardrank == rank_i) && (cardsuit == suit_i))
                {
                    inhand = true;
                    // check if valid card
                    if (hand.at(i)->canBePlayed(currentRank, currentSuit))
                    {
                        validcard = true;
                        Card* playedCard = hand.at(i);
                        currentRank = rank_i;
                        currentSuit = suit_i;

                        if (rank_i == "8")
                        {
                            string newsuit = "";
                            bool insuitvect = false;
                            cout << "What suit would you like to declare?" << endl;
                            cin >> newsuit;
                            
                            while (!insuitvect)
                            {
                                for (unsigned int i = 0; i < suits.size(); i++)
                                {
                                    if (suits.at(i) == newsuit)
                                    {
                                        insuitvect = true;
                                        currentSuit = newsuit;
                                    }
                                }
                                if (insuitvect) break;
                                cout << "That's not a suit in this deck. Try again." << endl;
                                cin >> newsuit;
                            }
                        }

                        playedCard->play();
                        hand.erase(hand.begin()+i);
                        return playedCard;
                    }
                }
            }

            if (!inhand)
            {
                cout << "That's not a card you have. Try again." << endl;
                cin >> cardrank >> cardsuit;
            }
            else if (!validcard)
            {
                cout << "You can't play that card. Try again." << endl;
                cin >> cardrank >> cardsuit;
            }
        }
    }

    // ai
    for(unsigned int i = 0; i < hand.size(); i++)
    {
        string rank_ai = hand.at(i)->getRank();
        string suit_ai = hand.at(i)->getSuit();
        if (hand.at(i)->canBePlayed(currentRank, currentSuit))
        {
            Card* playedcard_ai_ptr = hand.at(i);

            currentRank = rank_ai;
            currentSuit = suit_ai;
            
            playedcard_ai_ptr->play();

            //erase from player hang
            hand.erase(hand.begin()+i);


            return playedcard_ai_ptr;
        }
    }
    return nullptr;
}