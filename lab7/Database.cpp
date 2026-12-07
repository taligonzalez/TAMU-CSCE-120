# include "Database.h"

using std::string, std::vector;

// TODO: implement constructor using member initializer list
Database::Database() : stateParkList({}), camperList({}) {}

Database::~Database() {
	for (unsigned int i = 0; i < stateParkList.size(); ++i) {
		delete stateParkList.at(i);
	}
	
	for (unsigned int i = 0; i < camperList.size(); ++i) {
		delete camperList.at(i);
	}
}

void Database::addStatePark(string parkName, double entranceFee, double trailMiles) {
	INFO(parkName)
	INFO(entranceFee)
	INFO(trailMiles)

	// TODO: implement function
	StatePark* newstatepark = new StatePark(parkName, entranceFee, trailMiles);
	stateParkList.push_back(newstatepark);

	return;
}

void Database::addPassport(string camperName, bool isJuniorPassport) {
	INFO(camperName)
	INFO(isJuniorPassport)

	// TODO: implement function
	Passport* newpassport = new Passport(camperName, isJuniorPassport);
	camperList.push_back(newpassport);

	return;
}

void Database::addParkToPassport(string camperName, string parkName) {
	INFO(camperName)
	INFO(parkName)

	// TODO: implement function
	string foundname = "";
	string foundpark = "";
	unsigned int parkindex = 0;
	unsigned int nameindex = 0;

	for (unsigned int i = 0; i < camperList.size(); i++)
	{
		if (camperList.at(i)->getCamperName() == camperName)
		{
			foundname = camperName;
			nameindex = i;
		}
	}
	for (unsigned int i = 0; i < stateParkList.size(); i++)
	{
		if (stateParkList.at(i)->getParkName() == parkName)
		{
			foundpark = parkName;
			parkindex = i;
		}
	}

	if ((foundname != "") && (foundpark != ""))
	{
		camperList.at(nameindex)->addParkVisited(stateParkList.at(parkindex));
	}

	return;
}

vector<string> Database::getParksInRevenueRange(double lowerBound, double upperBound) {
	INFO(lowerBound)
	INFO(upperBound)

	// TODO: (optional) implement function
	
	return {};
}

vector<string> Database::getHikersAtLeastLevel(int level) {
	INFO(level)

	// TODO: (optional) implement function

	return {};
}
