#include "message-database.hpp"
#include "messenger-interface.hpp"

int main()
{
  messenger::MessageDatabase database;

  database.addMessage("Hi, see the snowfall!\nHow do you do?", true);
  database.addMessage("Good morning!\nI am fine!\nWhat plans for today?", false);
  database.addMessage("Great! Wish you every success.", true);
  database.addMessage("I will drive to the forest\nto make some photos.", true);
  database.addMessage("Have a nice trip!\nTake care on the roads!", false);
  database.addMessage("By the way, did you find a drummer?", false);
  database.addMessage("Not yet!\nWe will use records synthesized in FL Studio.", true);
  database.addMessage("Sounds good!", false);
  database.addMessage("Good luck!\nBe in touch!", false);
  database.addMessage("Thanks, of course!\nBye!", true);

  messenger::MessengerInterface interface(database);
  return interface.run();
}
