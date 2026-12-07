#include<cctype>
#include<stdexcept>
#include "Card.h"
using std::string;

Card::Card(string rank, string suit) : rank(rank), suit(suit), timesPlayed(0) {
    // TODO: implement constructor checks

    //empty
    if (rank == "") throw std::invalid_argument("(CARD) RANK CONSTRUCTOR: EMPTY RANK");
    if (suit == "") throw std::invalid_argument("(CARD) SUIT CONSTRUCTOR: EMPTY SUIT");

    //nonnumeric
    for (unsigned int i = 0; i < rank.size(); i++)
    {
        if (!std::isalnum(rank.at(i))) throw std::invalid_argument("(CARD) RANK CONSTRUCTOR: NONALNUM RANK");
    }
    for (unsigned int i = 0; i < suit.size(); i++)
    {
        if (!std::isalnum(suit.at(i))) throw std::invalid_argument("(CARD) SUIT CONSTRUCTOR: NONALNUM SUIT");
    }
}

string Card::getRank() {
    // TODO: implement getter
    return rank;
}

string Card::getSuit() {
    // TODO: implement getter
    return suit;
}

int Card::getTimesPlayed() {
    // TODO: implement getter
    return timesPlayed;
}

bool Card::canBePlayed(string currentRank, string currentSuit){
    // TODO: return whether or not this card can legally be played given that the previous card
    //  played had rank currentRank and suit currentSuit
    if (rank == currentRank || suit == currentSuit || rank == "8") return true;
    return false;
}

//You don't need to modify this
void Card::play(){
    timesPlayed++;
}