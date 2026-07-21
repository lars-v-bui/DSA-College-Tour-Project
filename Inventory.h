#ifndef INVENTORY_H_ 
#define INVENTORY_H_

//headers
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include "Souvenirs.h"
#include "Trip.h"

//code
class souvenirs{
  public:
    //vector
      std::vector<std::string> collegeName;
      std::vector<std::string> itemName;
      std::vector<std::string> itemPrice;
      std::vector<std::string> addItem;
      std::vector<std::string> addPrice;

    //variable(s)
      std::string collegeInput;
      std::string itemInput;
      std::string priceInput;
      std::string addItemInput;
      std::string addPriceInput;

    //functions
    void readCollegeName(std::vector<std::string> &collegeName){
      //variable(s)
      std::string currentLine;
      std::string previousName = "placeholder"; //placeholder is being used to see if there are repeats of the same colleges when reading in

      //opening the csv file
      std::ifstream college("Distances.csv");

      //code
      if(!college.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the current colleges csv file\n";
        return;
      }
      
      //reading the csv file line by line
      std::getline(college, currentLine); //this will skip the header line in the beginning of the csv file
      while(std::getline(college, currentLine)){
        //variable(s)
        std::stringstream ss(currentLine);
        std::string currentName;

        //code
        if(currentLine[0] == '"'){
          std::size_t name = currentLine.find('"', 1); //finds the ending of the "
          if(name != std::string::npos){
            currentName = currentLine.substr(1, name - 1); //this will find the beginning " and add the ending part
          }
        }
        else{
          //this will determine the size of the college name(parsing) until the ','
          std::size_t name = currentLine.find(',');
          //grabbing the college name from the beginning to the comma
          currentName = currentLine.substr(0, name);
        }
        //checking if there are repeats of the same college name(s)
        if(currentName != previousName){
          collegeName.push_back(currentName); //adding the current name of college into the vector
          previousName = currentName;
        }
      }
    }

    /*i want this function to grab all the current colleges items and store into a vector*/
    void readItemName(std::vector<std::string> &itemName, std::string &collegeInput){
      //variable(s)
      std::string currentLine;
      
      //opening the csv file
      std::ifstream item("Souvenirs.csv");
      
      //code
      if(!item.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the current items csv file\n";
        return;
      }
      //reading the csv file line by line
      std::getline(item, currentLine);//skipping the header file in the souvenir.csv file
      while(std::getline(item, currentLine)){
        //variable(s)
        std::stringstream ss(currentLine);
        std::string collegeName,itemNames;
        std::string dummyField;
        
        //code
        if(currentLine[0] == '"') {
          std::getline(ss, dummyField, '"');
          std::getline(ss, collegeName, '"');
          std::getline(ss, dummyField, ',');
        }
        else{
          std::getline(ss, collegeName, ',');
        }
        //std::getline(ss, collegeName, ','); //grabbing the college name
        if(collegeName.front() == '"' && collegeName.back() == '"') {
            // Remove the quotes
            collegeName = collegeName.substr(1, collegeName.size() - 2);
        }
        if(collegeName != collegeInput){ //checking if the college name is the same as the inputted college name
          continue;
        }
        std::getline(ss, itemNames, ','); //grabbing the item name
        size_t start = itemNames.find_first_not_of(" \t");
        size_t end = itemNames.find_last_not_of(" \t");
        if(start != std::string::npos && end != std::string::npos) {
          itemNames = itemNames.substr(start, end - start + 1);
        }
        itemName.push_back(itemNames);
      }
    }

    /*i want this function to read in the vector of the college items and the variable collegeInput and input the prices of each item into a vector */
    void readItemPrice(std::vector<std::string> &itemPrice, std::string &collegeInput){
      //variable(s)
      std::string currentLine;

      //opening the csv file
      std::ifstream price("Souvenirs.csv");

      //code
      if(!price.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the current items csv file\n";
        return;
      }
      //reading the csv file line by line
      std::getline(price, currentLine);//skipping the header
      while(getline(price, currentLine)){
        //variable(s)
        std::stringstream ss(currentLine);
        std::string collegeName, souvenirItem, souvenirPrice;
        std::string dummyField;
        
        //code
        if(currentLine[0] == '"') { //checking if the colleges are inside quotation
          getline(ss, dummyField, '"');
          getline(ss, collegeName, '"');
          getline(ss, dummyField, ',');
        }
        else {
          getline(ss, collegeName, ',');
        }
        if(collegeName != collegeInput){ //checking if the college name is the same as the inputted
          continue;
        }
        std::getline(ss, souvenirItem, ','); //grabbing the souvenir name
        std::getline(ss, souvenirPrice, ','); //grabbing the souvenir price
        size_t start = souvenirPrice.find_first_not_of(" \t");
        size_t end = souvenirPrice.find_last_not_of(" \t");
        if(start != std::string::npos && end != std::string::npos) {
            souvenirPrice = souvenirPrice.substr(start, end - start + 1);
        }
        itemPrice.push_back(souvenirPrice);
      }
    }

    /*i want to be able to read in the new colleges into the vector collegeNames*/
    void readNewCollegeName(std::vector<std::string> &collegeName){
      //variable(s)
      std::string currentLine;

      /*
      //vector
      std::vector<std::string> dumpNames;
      */
            
      //opening csv file
      std::ifstream newCollege("NewCampuses.csv");
      
      //code
      if(!newCollege.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the new colleges csv file\n";
        return;
      }

      /*
      //dump the old campususes into a temporary vector
      for(const auto &name : collegeName){//moving the college names into a temporary vector
        dumpNames.push_back(name);
      }
      */
      
      //reading the csv file line by line
      std::getline(newCollege, currentLine);
      while(std::getline(newCollege, currentLine)){
        //variable
        std::string currentName;

        //code
        if(currentLine[0] == '"'){
          std::size_t name = currentLine.find('"', 1);
          if(name != std::string::npos){
            currentName = currentLine.substr(1, name - 1);
          }
        }
        else{
          std::size_t name = currentLine.find(',');
          currentName = currentLine.substr(0, name);
        }
        //checking if the word is found in the vector
        auto it = std::find(collegeName.begin(), collegeName.end(), currentName);
        if(it == collegeName.end()){ //if it wasn't found in the vector
          collegeName.push_back(currentName);
        }
      }
    }

    /*i want to be able to change the price of the items when grabbing the souvenirs list*/
    void changeItemPrice(std::vector<std::string> &itemPrice, std::vector<std::string> &itemName, std::string &collegeInput, std::string &itemInput, std::string priceInput){
      //variable(s)
      bool itemFound = false;
      std::string formattedPrice = "$" + priceInput;
      
      //code
      if(itemName.size() != itemPrice.size()){//checking if the vectors are the same size
        std::cout << "the two sizes are not the same";
        return;
      }
      
      for (size_t i = 0; i < itemName.size(); ++i){//searches though the item to see if the item is in the vector
        if(itemName[i] == itemInput){
          itemPrice[i] = formattedPrice;
          itemFound = true;
          break;
        }
      }
      if(!itemFound){
        std::cout << "item not found\n";
      }
    }

    void updatePriceCSV(const std::vector<std::string> &itemPrice, std::string collegeInput, std::string itemInput, std::string priceInput){
      //variable(s)
      std::string currentLine;
      std::stringstream temp;//used to input the header into the temporary vector

      //vector
      std::vector<std::string> updatedLines; //stores the updated lines
      
      //opening the csv file
      std::fstream price("Souvenirs.csv", std::ios::in | std::ios::out);

      //code
      if(!price.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the current items csv file\n";
        return;
      }
      
      std::getline(price, currentLine);
      temp << currentLine << "\n";
      updatedLines.push_back(temp.str());
      while(std::getline(price, currentLine)){
        //variable(s)
        std::stringstream ss(currentLine);
        std::string college, item, prices;
        std::string dummyField;
        std::stringstream format;//creates the blueprint for the formatting of the csv file

        //code
        if(currentLine[0] == '"') { //checking if the colleges are inside quotation
          getline(ss, dummyField, '"');
          getline(ss, college, '"');
          getline(ss, dummyField, ',');
        } 
        else {
          getline(ss, college, ',');
        }
        std::getline(ss, item, ',');
        std::getline(ss, prices, ',');

        if(college == collegeInput && item == itemInput){
          prices = "$" + priceInput;
        }
          /*
        //debug
        std::cout << "debug prices: \n colleges~ " << college << "\n items~ " << item << "\n prices~ " << prices << "\n \n";*/

        //updating the parsed inputs into the csv file
        //if(!(college == collegeInput && item == itemInput)){
          //checking if the college has ""
          if(currentLine[0] == '"'){
            format << '"' << college << '"' << "," << item << "," << prices << "\n";
            updatedLines.push_back(format.str());
          }
          else{
            format << college << "," << item << "," << prices << "\n";
            updatedLines.push_back(format.str());
          }
        //}
          /*
          //debug
          std::cout << "vector outputs: \n";
          for(const auto &name : updatedLines){
            std::cout << name;
          }*/
      }
      price.close();
      std::fstream sin("Souvenirs.csv", std::ios::in | std::ios::out | std::ios::trunc); //this is to empty the csv file of the old data
      price.clear();
      price.seekp(0);
      for(const auto &line : updatedLines){
        //debug
      //std::cout << "debug: " << line << "\n";
        sin << line;

        //std::cout << "debug part 2: " << line << "\n";
      }
      
    }

    //checking if the files got changed in the souvenirs.csv file
    void displayCSVContents(){
      //varaible(s)
      std::string currentLine;
      
      //opening the csv file
      std::ifstream fileChange("Souvenirs.csv");
  
      //code
      if(!fileChange.is_open()) {
        std::cerr << "Unable to open file.\n";
        return;
      }
      while(std::getline(fileChange, currentLine)){
        std::cout << currentLine << "\n";
      }
    }

    /*i want this function to be able to read in the manual inputs of the new items inside the college */
    void readNewItem(std::vector<std::string> &addItem, std::string addItemInput){
      //variable(s)
      //code
      if(!addItemInput.empty()){
        addItem.push_back(addItemInput);//adding the item into the new item
      }
    }

    /*i want this function to be able to reach the manual inputs of the new prices inside the college*/
    void readNewPrice(std::vector<std::string> &addPrice, std::string addPriceInput){
      //variable(s)
      //code
      if(!addPriceInput.empty()){
        addPrice.push_back(addPriceInput);//adding the price into the new price
      }
    }

    /*i want to be able to add the new item names and prices into the csv function*/
    void addNewItemCSV(std::vector<std::string> &addItem, std::vector<std::string> &addPrice, std::string &collegeInput){
      //variable(s)
      std::string currentLine;
      std::stringstream temp;
      std::string formatName;
      
      //vector
      std::vector<std::string> tempInput;

      //opening the csv file
      std::fstream newItem("Souvenirs.csv", std::ios::in | std::ios::out);
      
      //code
      if(!newItem.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the current items csv file\n";
        return;
      }

      while(std::getline(newItem, currentLine)){
        //variable(s)
        std::stringstream ss(currentLine);
        std::string college, dummyField;
        std::stringstream format;

        //code
        if(currentLine[0] == '"') { //checking if the colleges are inside quotation
          getline(ss, dummyField, '"');
          getline(ss, college, '"');
          getline(ss, dummyField, ',');
        } 
        else {
          getline(ss, college, ',');
        }
        format << currentLine << "\n";
        tempInput.push_back(format.str());

        //checking if the college and collegeInput are the same
        if(college == collegeInput){
          if(currentLine[0] == '"'){
            formatName = '"' + collegeInput + '"';
          }
          else{
            formatName = collegeInput;
          }
        }
      }
      //adding the new item and price into the temporary vector
      for (size_t i = 0; i < addItem.size(); ++i) {
        temp.str(""); //resetting temp
        temp << formatName << "," << addItem[i] << ",$" << addPrice[i] << "\n";
        tempInput.push_back(temp.str());//adding temp into the vector
      }
      /*//debug
      for(const auto &name : tempInput){
        std::cout << "debug vector: " << name << "\n";
      }//debug end*/
      newItem.close();
      std::fstream sin("Souvenirs.csv", std::ios::in | std::ios::out | std::ios::trunc); //this is to empty the csv file of the old data
      newItem.clear();
      newItem.seekp(0);
      for(const auto &line : tempInput){
        sin << line;
      }
    }

    /*i want to be able to remove item from the csv file*/
    void removeItemCSV(std::string itemInput, std::string collegeInput){
      //variable(s)
      std::string currentLine;

      //vector
      std::vector<std::string> tempInput;

      //opening the csv file
      std::fstream removeItem("Souvenirs.csv", std::ios::in | std::ios::out);

      //code
      if(!removeItem.is_open()){ //checking if the file opened correctly
        std::cout << "unable to open the current items csv file\n";
        return;
      }

      while(std::getline(removeItem, currentLine)){
        //variable(s)
        std::stringstream ss(currentLine);
        std::string college, item, prices;
        std::string dummyField;
        std::stringstream format;//creates the blueprint for the formatting of the csv file

        //code
        if(currentLine[0] == '"') { //checking if the colleges are inside quotation
          getline(ss, dummyField, '"');
          getline(ss, college, '"');
          getline(ss, dummyField, ',');
        } 
        else {
          getline(ss, college, ',');
        }
        std::getline(ss, item, ',');
        std::getline(ss, prices, ',');

        if(!(itemInput == item && college == collegeInput)){
          format << currentLine << "\n";
          tempInput.push_back(format.str());
        }
      }

      //opening and closing the csv file
      removeItem.close();
      std::fstream sin("Souvenirs.csv", std::ios::in | std::ios::out | std::ios::trunc);
      removeItem.clear();
      removeItem.seekp(0);
      for(const auto &line : tempInput){
        sin << line;
      }
    }

  private: 
};

//calling out the different colleges
void displayCollegeName(){
  //variable(s)
  int count = 0;
  
  //calling the class
  souvenirs souvenirs; 
  souvenirs.readCollegeName(souvenirs.collegeName);

  //code
  for(const auto &name : souvenirs.collegeName){
    std::cout << "[" << count << "] " << name << "\n";
    count++;//incrementing the count
  }
  std::cout << "\n";
}

//asking the user what college they want to see
void searchCollegeName(souvenirs &souvenirs){
  //variable(s)
  int numberInput = 0;

  //vector
  std::vector<std::string> collegeNameTemp;
  
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);

  //code
  std::cout << "Enter a college name you would like to search for: \n";//asking the user what college they want to look for
  std::cin >> numberInput;

  for(const auto &name : souvenirs.collegeName){//moving the college names into a temporary vector
    collegeNameTemp.push_back(name);
  }

  if(numberInput >= 0 && numberInput < collegeNameTemp.size()){
    souvenirs.collegeInput = collegeNameTemp[numberInput];
  }
  else{
    std::cout << "Invalid input! Please enter a valid number.\n";
  }
}

//inputting the college items
void searchItemName(souvenirs &souvenirs){
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.readItemName(souvenirs.itemName, souvenirs.collegeInput);
}

//outputting the items from the certain college
void printItems(souvenirs &souvenirs){
  //variable(s)
  int count = 0;
  
  //vector
  std::vector<std::string> dumpingItems;
  
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.readItemName(souvenirs.itemName, souvenirs.collegeInput);
  
  //code
  for(const auto &name : souvenirs.collegeName){
    dumpingItems.push_back(name);
  }
  for(const auto& name : souvenirs.itemName){
    std::cout << "[" << count << "] " << name << "\n";
    count++;
  }
  std::cout << "\n";
}

//just calling the item prices
void searchItemPrices(souvenirs &souvenirs){
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.readItemPrice(souvenirs.itemPrice, souvenirs.collegeInput);
}

//prints the prices from the items list
void printPrices(souvenirs &souvenirs){
  //variable(s)
  int count = 0;
  
  //vector 
  std::vector<std::string> dumpingPrices;

  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.readItemPrice(souvenirs.itemPrice, souvenirs.collegeInput);

  //code
  for(size_t i = 0; i < souvenirs.itemName.size(); ++i) {
    std::cout << "[" << count << "] " << souvenirs.itemName[i] << ": " << souvenirs.itemPrice[i] << "\n";
    count++;
  }
  std::cout << "\n";
}

//adding the new colleges
void addingNewColleges(souvenirs &souvenirs){
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.readNewCollegeName(souvenirs.collegeName);
}

//prints out the new colleges
void printNewColleges(souvenirs &souvenirs){
  //variable(s)
  int count = 0;
  
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.readNewCollegeName(souvenirs.collegeName);
  
  //code
  for(const auto& name : souvenirs.collegeName) {
    std::cout << "[" << count << "] " << name << "\n";
    count++;
  }
  std::cout << "\n";
}

//asking the user if they want to change the price of the item
void userChangeItemPrice(souvenirs &souvenirs){
  //variable(s)
  int numberInput = 0;

  //vector
  std::vector<std::string> dumpingItems;
  
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  
  //code
  std::cout << "What item would you like to change the price of? \n";
  std::cin >> numberInput;

  for(const auto &name : souvenirs.itemName){//moving the item names into a temporary vector
    dumpingItems.push_back(name);
  }

  if(numberInput >= 0 && numberInput < dumpingItems.size()){
    souvenirs.itemInput = dumpingItems[numberInput];
  }
  else{
    std::cout << "Invalid input! Please enter a valid number.\n";
  }
}

//the user is asking for the price of the item
void userInputPrice(souvenirs &souvenirs){
  //variable(s)
  std::string priceInput;
  
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  //souvenirs.readItemPrice(souvenirs.itemPrice, souvenirs.collegeInput);
  souvenirs.changeItemPrice(souvenirs.itemPrice, souvenirs.itemName, souvenirs.collegeInput, souvenirs.itemInput, souvenirs.priceInput);
  
  //code
  std::cout << "Enter a price: \n";  
  std::cin >> priceInput;
  //updating the priceInput in the function
  souvenirs.priceInput = priceInput;
  souvenirs.changeItemPrice(souvenirs.itemPrice, souvenirs.itemName, souvenirs.collegeInput, souvenirs.itemInput, souvenirs.priceInput);
}

//outputting the new price
void displayNewPrices(souvenirs &souvenirs){
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  souvenirs.changeItemPrice(souvenirs.itemPrice, souvenirs.itemName, souvenirs.collegeInput, souvenirs.itemInput, souvenirs.priceInput);

  //code
  for (size_t i = 0; i < souvenirs.itemName.size(); ++i) {
    std::cout << souvenirs.itemName[i] << ": " << souvenirs.itemPrice[i] << std::endl;
  }
  std::cout << "\n";
}

//adding the new items manually
void addingNewItems(souvenirs &souvenirs){
  //variable(s)
  std::string itemInputs;
  
  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  //souvenirs.readNewItem(souvenirs.addItem, souvenirs.addItemInput);

  //code
  std::cout << "Input the new item: \n";
  //std::cin >> itemInputs;
  std::cin.ignore();
  std::getline(std::cin , itemInputs);
/*  
  std::getline(std::cin, souvenirs.addItemInput);*/
  souvenirs.addItemInput = itemInputs;
  souvenirs.readNewItem(souvenirs.addItem, souvenirs.addItemInput);
}

//adding the new prices manually
void addingNewPrices(souvenirs &souvenirs){
  //variable(s)
  std::string pricesInputs;

  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);
  //souvenirs.readNewPrice(souvenirs.addPrice, souvenirs.addPriceInput);

  //code
  std::cout << "Input the new price: \n";
  std:: cin >> pricesInputs;

  souvenirs.addPriceInput = pricesInputs;
  souvenirs.readNewPrice(souvenirs.addPrice, souvenirs.addPriceInput);
}

//deleting the new items manually
void deletingItemsInput(souvenirs &souvenirs){
  //variable(s)
  std::string itemInputs;

  //calling the class
  souvenirs.readCollegeName(souvenirs.collegeName);

  //code
  std::cout << "Input the item you would like to remove: \n";
  std::cin.ignore();
  std::getline(std::cin , itemInputs);
  souvenirs.itemInput = itemInputs;

  souvenirs.removeItemCSV(souvenirs.itemInput, souvenirs.collegeInput);
  
}
#endif