
#include <iostream>
#include <fstream>
#include <string>

// projekt


class BankAccount {

private:
	std::string accountNumber;
	std::string accountHolderName;
	double balance;

public: 
	// Create Constructor to initialize the account details 

	BankAccount(std::string accNum, std::string accName, double initBalance) {

		accountNumber = accNum;
		accountHolderName = accName;
		balance = initBalance;

	}

	// create the defualt constructor for creating an empty account object


	BankAccount() {


		accountNumber = "";
		accountHolderName = "";
		balance = 0.0;


	}


	//Method to deposit money into the account 

	void deposit(double amount) {

		if (amount > 0) {

			balance += amount; // Add the amount to the current balance
			std::cout << "Deposited: $" << amount << " | New Balance is: $" << balance << std::endl;


		}
		else {

			std::cout << " Deposit amount must be positive! " << std::endl;

		}
	}

	// Method to withdraw money from the account 

	void withdraw(double amount) {

		if (amount > 0 && amount <= balance) {

			balance -= amount; // subtract the amount from the current balance 
			std::cout << "Withdraw: $" << amount << "| New Balance is: $" << balance << std::endl;
		}
		else {

			std::cout << "Insufficient funds or invalid amount! " << std::endl;

		}

	}


	// Method to check the current account balance 

	void checkBalance() const
	{
		// methodens kod

		std::cout << "Account balance: $" << balance << std::endl;
	}


	// Method to save account details to a file

	void saveToFile() const{

		// create and open a file named after the account number 

		std::ofstream file(accountNumber + ".text");

		if (file.is_open()) {

			file << accountNumber << std::endl; // Save account number 
			file << accountHolderName << std::endl; // save account holders name
			file << balance << std::endl; // save current balance;
			file.close();  // Close file

			std::cout << "Account details saved to" << accountNumber << ".txt" << std::endl;


		}
		else {

			std::cout << "Unable to open file!" << std::endl;
		}


	}


	// Static Method to load account details from a file

	//Static Method to load account details from a file
	static BankAccount loadFromFile(std::string accNum) {
		std::ifstream file(accNum + ".txt");
		std::string accName;
		double bal;

		if (file.is_open()) {
			getline(file, accNum);      //Read account number from the file
			getline(file, accName);     //Read account holder name from the file
			file >> bal;                //Read balance from the file
			file.close();

			//Return a new BankAccount object initialized with the loded data
			return BankAccount(accNum, accName, bal);
		}
		else {
			std::cout << "N existing account fund with that number. You need to create a new account." << std::endl;
			//Return an empty BankAccount object in case of failure
			return BankAccount();
		}


	}

	// Method to check if the account is valid (non-empty)

	bool isValid() const {

		return !accountNumber.empty();
	}



};

int main()
{

	std::string accNum;

	//Prompts the user for their account number
	std::cout << "Enter Account Number: ";
	std::cin >> accNum;

	//Attempt t load an existing account
	BankAccount account = BankAccount::loadFromFile(accNum);

	//If the account dose not exist, prompt the user to create a new one
	if (!account.isValid()) {
		std::string accName;
		double initialBalance;

		std::cout << "\nCreating a new account...\n";
		std::cout << "Enter Account Holder Name: ";
		std::getline(std::cin >> std::ws, accName);
		std::cout << "Enter Initial Balance: $";
		std::cin >> initialBalance;

		//Create a new BankAccount object using the user's input
		account = BankAccount(accNum, accName, initialBalance);
	}



	int choice;

	do {
		//Display menu option for user interaction
		std::cout << "\nBank Menu: \n";
		std::cout << "1. Deposit Amount\n";
		std::cout << "2. Withdraw Amount\n";
		std::cout << "3. Check Balance\n";
		std::cout << "4. Save Account\n";
		std::cout << "5. Exit\n";

		std::cout << "Choose an option: ";
		std::cin >> choice;

		switch (choice) {
		case 1: {
			double amount;
			//User input for deposit amount
			std::cout << "Enter amount to deposit: $";
			std::cin >> amount;

			//Call the deposit function
			account.deposit(amount);
			break;
		}
		case 2: {
			double amount;
			//User input for withdrawal amount
			std::cout << "Enter amount to withdraw: $";
			std::cin >> amount;

			//Call the Withdraw function
			account.withdraw(amount);
			break;
		}
		case 3: {


			//call the check balance function to display the current balance
			account.checkBalance();
			break;

		}

		case 4: {

			// Call to saveToFile function to save account details to a file

			account.saveToFile();
			break;

		}

		case 5: {


			std::cout << "Existing..." << std::endl;
			break;
		}
		default:
			std::cout << "Invalid option! Try again.. " << std::endl;

		}

	} while (choice != 5);

	return 0;
}


