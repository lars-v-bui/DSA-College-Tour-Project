#include "Inventory.h"

int main(){
  //variable(s)
  std::string askUserInput;

  //calling the class
  souvenirs souvenirs;
  
  //code
  displayCollegeName();

  std::cout << "Would you like to add new colleges?[yes/no] \n";
  std::cin >> askUserInput;
  if(askUserInput == "yes"){
    std::cout << "would you like to display the new colleges?[yes/no] \n";
    std::cin >> askUserInput;
    if(askUserInput == "yes"){
      printNewColleges(souvenirs);
    }
    else{
      addingNewColleges(souvenirs);//adding the new colleges
    }
  }
  
  std::cout << "Would you like to search a certain college?[yes/no] \n"; //asking the user if they want to search a college
  std::cin >> askUserInput;
  if(askUserInput == "yes"){ //if the user wants to search a college
    searchCollegeName(souvenirs);

    //std::cout << souvenirs.collegeInput << "\n";
    std::cout << "Would you like to see the items from the college?[yes/no] \n";
    std::cin >> askUserInput;
    if(askUserInput == "yes"){
      printItems(souvenirs);//prints the items from the certain college
    }
    else {
      searchItemName(souvenirs);
    }

    std::cout << "Would you like to see the prices from the items?[yes/no] \n";
    std::cin >> askUserInput;
    if(askUserInput == "yes"){
      printPrices(souvenirs);//prints the prices from the items
    }
    else{
      searchItemPrices(souvenirs);
    }
  }

  std::cout << "Would you like to change the price of an item?[yes/no] \n";
  std::cin >> askUserInput;
  if(askUserInput == "yes"){
    userChangeItemPrice(souvenirs);//asks for the item
    userInputPrice(souvenirs);//asks for the price of the item
    std::cout << "Would you like to display the new prices?[yes/no] \n";
    std::cin >> askUserInput; //looking at the input of the college name
    if(askUserInput == "yes"){
      displayNewPrices(souvenirs);//outputs the new price in the list
    }
    souvenirs.updatePriceCSV(souvenirs.itemPrice, souvenirs.collegeInput, souvenirs.itemInput, souvenirs.priceInput);//updates the csv file with the new price
    
    std::cout << "Would you like to display the csv file?[yes/no] \n";
    std::cin >> askUserInput;
    if(askUserInput == "yes"){
      souvenirs.displayCSVContents();//displays the csv file
    }
  }

  std::cout << "Would you like to add more items into the college?[yes/no] \n";
  std::cin >> askUserInput;
  if(askUserInput == "yes"){
    while(askUserInput == "yes"){//repeating until the user is done with adding more items into the csv file
      addingNewItems(souvenirs);
      addingNewPrices(souvenirs);
      std::cout << "Would you like to add more items into the college?[yes/no] \n";
      std::cin >> askUserInput;
    }

    souvenirs.addNewItemCSV(souvenirs.addItem, souvenirs.addPrice, souvenirs.collegeInput);
    std::cout << "Would you like to display the csv file?[yes/no] \n";
    std::cin >> askUserInput;
    if(askUserInput == "yes"){
      souvenirs.displayCSVContents();
    }
  }

  std::cout << "Would you like to remove an item from the college?[yes/no] \n";
  std::cin >> askUserInput;
  if(askUserInput == "yes"){
    deletingItemsInput(souvenirs);
    std::cout << "Would you like to display the csv file?[yes/no] \n";
    std::cin >> askUserInput;
    if(askUserInput == "yes"){
      souvenirs.displayCSVContents();
    }
  }

  return 0;
}