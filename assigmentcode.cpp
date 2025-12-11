#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

const int max_user = 100;
const int max_review = 1000;

string user_ID[max_user];
string user_name[max_user];
string user_country[max_user];
string user_state[max_user];
string user_email[max_user];
string user_category[max_user];
int user_point[max_user];

string review_user_ID[max_review];
int review_rating[max_review];
string review_statement[max_review];
string review_hotel_name[max_review];

int loadUser(const string&, string[], string[], string[], string[], string[], string[], int[], int);
int loadReview(const string&, string[], int[], string[], string[], int);

void displayMenu();
void listReviewsByUser(const string[], const int[], const string[], const string[], int, const string&);
void listReviewsByHotel(const string[], const string[], int, const string&);
void displayUserInfo(const string[], const string[], const string[], const string[], const string[], const string[], const int[], int);
void displayPositiveReviews(const string[], const int[], const string[], const string[], int, const string&);
void displaySummary(int, int, const int[]);
void displayUserByCategory(const string[], const string[], const string[], const string[], const string[], const string&, const int[], int);
void addNewReview(const string[], const int[], const string[], const string[], int&, int&);
bool isUserIdExist(const string&, const string[], int);
void saveNewReview(const string&, int, const string&, const string&);
string toLowercase(const string&);


int main()
{
	cout << "This program is completed by: Lim Chuan Wen\n";
	cout << "Date: 24th December 2025.\n";
	
	int user_count = loadUser("users.txt", user_ID, user_name, user_country, user_state, user_email, user_category, user_point, max_user);
	int review_count = loadReview("reviews.txt", review_user_ID, review_rating, review_statement, review_hotel_name, max_review);
	
	if(user_count == -1 || review_count == -1)
	{
		cerr << "Error: Required files are missing. Please ensure all files exist." << endl;
		return 1;
	}
	
	int choice;
	
	do
	{
		displayMenu();
		cout << "Please enter a choice: ";
		cin >> choice;
		while(choice < 1 || choice > 14)
		{
			cout << "Invalid choice! Please enter again!" << endl;
			cout << "Please enter a choice: ";
			cin >> choice;
		}
		switch(choice)
		{
			case 1:
				{
					string user_ID_input;
					cout << "Please enter an User ID: ";
					cin >> user_ID_input;
					listReviewsByUser(review_user_ID, review_rating, review_statement, review_hotel_name, review_count, user_ID_input);
					break;
				}
			case 2:
				{
					string hotel_name_input;
					cout << "Please enter a hotel name: ";
					cin.ignore();
					getline(cin, hotel_name_input);
					listReviewsByHotel(review_hotel_name, review_statement, review_count, hotel_name_input);
					break;
				}
			case 3:
				{
					displayUserInfo(user_ID, user_name, user_country, user_state, user_email, user_category, user_point, user_count);
					break;
				}
			case 4:
				{
					string hotel_name_input;
					cout << "Enter a hotel name: ";
					cin.ignore();
					getline(cin, hotel_name_input);
					displayPositiveReviews(review_user_ID, review_rating, review_statement, review_hotel_name, review_count, hotel_name_input);
					break;
				}
			case 5:
				{
					displaySummary(user_count, review_count, user_point);
					break;
				}
			case 6:
				{
					displayUserByCategory(user_ID, user_name, user_country, user_state, user_email, user_category, user_point, user_count);
					break;
				}
			case 7:
				{
					displayTopReviewerLeaderboard();
					break;
				}
			case 8:
				{
					displayTop3UsersMostReviews();
					break;
				}
			case 9:
				{
					hotelRatingSummary();
					break;
				}
			case 10:
				{
					string user_ID_input, comment_input, hotel_input;
					int rating_input;
					cout << "Enter User ID: ";
					cin >> user_ID_input;
					cout << "Enter rating (on a scale of 1 to 5): ";
					cin >> rating_input;
					cout << "Enter comment: ";
					getline(cin, comment_input);
					cout << "Enter hotel name: ";
					cin >> hotel_input;
					
					addNewReview(user_ID_input, rating_input, comment_input, hotel_input, user_count, review_count);
					cout << "========================================" << endl;
            		cout << "Saving the review..." << endl;
            		cout << "The review has been successfully added!" << endl;
            		break;
				}
			case 11:
				{
					sortUserByPoints();
					break;
				}
			case 12:
				{
					sortHotelByReview();
					break;
				}
			case 13:
				{
					
				}
			case 14:
				{
					cout << "Thank you for using TravelGo's Hotel Review & Membership System." << endl;
					cout << "Exiting the program." << endl;
					break;
				}
		}
	}
	while(choice != 14);
}

loadUser(const string& filename, string user_ID[], string user_name[], string user_country[], string user_state[], string user_email[], string user_category[], int user_point[], int max_user)
{
	ifstream inFile(filename);
	if(!inFile)
	{
		return -1;
	}
	
	int count = 0;
	while(count < max_user && inFile >> user_ID[count] >> user_name[count] >> user_country[count] >> user_state[count] >> user_email[count] >> user_category[count])
	{
		inFile.ignore();
		getline(inFile, user_point[count]);
		count++;
	}
	inFile.close();
	return count;
}

loadReview(const string& filename, string review_user_ID[], int review_rating[], string review_statement[], string review_hotel_name[], int max_review)
{
	ifstream inFile(filename);
	if(!inFile)
	{
		return -1;
	}
	
	int count = 0;
	while(count < max_review && inFile >> review_user_ID[count] >> review_rating[count] >> review_statement[count])
	{
		inFile.ignore();
		getline(inFile, review_hotel_name[count]);
		count++;
	}
	inFile.close();
	return count;
}

void displayMenu()
{
	cout << "=======================================================" << endl;
	cout << "Welcome to TravelGo's Hotel Review & Membership System!" << endl;
	cout << "=======================================================" << endl;
	cout << setw(3) << "1." << "Display all reviews by a user" << endl;
	cout << setw(3) << "2." << "Display all reviews for a hotel" << endl;
	cout << setw(3) << "3." << "Display complete user information" << endl;
	cout << setw(3) << "4." << "Display positive reviews (rating 4 or 5) for a hotel" << endl;
	cout << setw(3) << "5." << "Display summary of activities" << endl;
	cout << setw(3) << "6." << "Display users grouped by membership category" << endl;
	cout << setw(3) << "7." << "Top Reviewer Leaderboard" << endl;
	cout << setw(3) << "8." << "Display Top 3 users with most reviews" << endl;
	cout << setw(3) << "9." << "Display hotel rating summary" << endl;
	cout << setw(3) << "10." << "Add new review" << endl;
	cout << setw(3) << "11." << "Sort users by points" << endl;
	cout << setw(3) << "12." << "Sort hotels by number of reviews" << endl;
	cout << setw(3) << "13." << "Search for keyword in reviews" << endl;
	cout << setw(3) << "14." << "Exit the program" << endl;
	cout << "=======================================================" << endl;
}

void listReviewsByUser(const string review_user_ID[], const int review_rating[], const string review_statement[], const string review_hotel_name[], int review_count, const string& user_ID)
{
	bool found = false;
	for(int i = 0; i < review_count; i++)
	{
		if(toLowercase(review_user_ID[i]) == toLowercase(user_ID[i]))
		{
			found = true;
			cout << "Rating: " << review_rating[i] << endl;
			cout << "Comment: " << review_statement[i] << endl;
			cout << "Hotel Name: " << review_hotel_name[i] << endl;
			cout << "--------------------------------------------------" << endl;
		}
	}
	if(!found)
		{
			cout << "No reviews found for User ID: " << user_ID << endl;
		}
}

void listReviewsByHotel(const string review_hotel_name, const string review_statement[], int review_count, const string& hotel_name_input)
{
	bool found = false;
	for(int i = 0; i < review_count; i++)
	{
		while(toLowercase(review_hotel_name[i]) == toLowercase(hotel_name_input[i]))
		{
			found = true;
			cout << review_statement[i] << endl;
			cout << "---------------------------------------------------" << endl;
		}
	}
	if(!found)
		{
			cout << "No reviews found for " << hotel_name_input << endl;
		}
}

void displayUserInfo(const string user_ID[], const string user_name[], const string user_country[] const string user_state[], const string user_email[], const string user_category[], const int user_point[], int user_count)
{
	cout << "======================================" << endl;
	cout << "List of All User Information" << endl;
	cout << "--------------------------------------" << endl;
	cout << left << setw(10) << "User ID" << " | " 
		 << left << setw(15) << "Username" << " | " 
		 << left << setw(10) << "Country" << " | " 
		 << left << setw(10) << "State" << " | " 
		 << left << setw(18) << "Email" << " | " 
		 << left << setw(10) << "Category" << " | " 
		 << "Point" << endl;
	cout << "--------------------------------------" << endl;
	for(int i = 0; i < user_count; i++)
	{
		cout << left << setw(10) << user_ID[i] << " | " 
		 	 << left << setw(15) << user_name[i] << " | " 
		 	 << left << setw(10) << user_country[i] << " | " 
		 	 << left << setw(10) << user_state[i] << " | " 
		 	 << left << setw(18) << user_email[i] << " | " 
		 	 << left << setw(10) << user_category[i] << " | " 
		 	 << user_point[i] << endl;
	}
	cout << "--------------------------------------" << endl;
	cout << "Total number of user: " << user_count << " users" << endl;
	cout << "======================================" << endl;
}

void displayPositiveReviews(const string review_user_ID[], const int review_rating[], const string review_statement[], const string review_hotel_name[], int review_count, const string& hotel_name_input)
{
	bool found = false;
	cout << "========================================" << endl;
	cout << "List of Positive Reviews" << endl;
	cout << "----------------------------------------" << endl;
	cout << left << setw(10) << "User ID" << " | "
		 << left << setw(3) << "Rating" << " | "
		 << "Comment" << endl;
	cout << "----------------------------------------" << endl;
	for(int i = 0; i < review_count; i++)
	{
		while(toLowercase(review_hotel_name[i]) == toLowercase(hotel_name_input[i]) && review_rating[i] >= 4)
		{
			found = true;
			cout << left << setw(10) << review_user_ID[i] << " | "
		 		 << left << setw(3) << review_rating[i] << " | "
		         << review_statement[i]] << endl;
		}
	}
	if(!found)
	{
		cout << "No reviews found for " << hotel_name_input << endl;
	}
	cout << "=========================================" << endl;
}

void displaySummary(int user_count, int review_count, const int user_point[])
{
	int totalPoints = 0;
	for(int i = 0; i < user_count; i++)
	{
		totalPoints += user_point[i];
	}
	cout << "==========================================" << endl;
	cout << "Total number of users: " << user_count << endl;
	cout << "Total number of reviews: " << review_count << endl;
	cout << "Total points awarded system-wide: " << totalPoints << endl;
	cout << "==========================================" << endl;
}

void displayUserByCategory(const string user_ID[], const string user_name[], const string user_country[], const string user_state[], const string user_email[], const string& user_category, const int user_point[], int user_count)
{
	cout << "==========================================" << endl;
	cout << "================Platinum==================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Platinum")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(10) << user_state[i] << " | " 
		 	 	 << left << setw(18) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "===================Gold===================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Gold")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(10) << user_state[i] << " | " 
		 	 	 << left << setw(18) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "===================Silver==================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Silver")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(10) << user_state[i] << " | " 
		 	 	 << left << setw(18) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "===================Basic===================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Basic")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(10) << user_state[i] << " | " 
		 	 	 << left << setw(18) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "============================================" << endl;
}

void displayTopReviewerLeaderboard()
{
	int count[max_user] = {0};
	for(int i = 0; i < review_count; i++)
	{
		int idx = find_user_id(review_user_ID[i]);
		if(idx != -1)
		{
			count[idx]++;
		}
	}
	
	int idxs[max_user];
	for(int i = 0; i < user_count; i++)
	{
		idxs[i] = i;
	}
	for(int i = 0; i < user_count - 1; i++)
	{
		for(int j = 0; j < user_count -1; j++)
		{
			if(count[idxs[j]] < count[idxs[j + 1]])
			{
				swap(idxs[j], idxs[j + 1]);
			}
		}
	}
	
	cout << "==========================================" << endl;
	cout << "Top Reviewer Leaderboard" << endl;
	cout << "------------------------------------------" << endl;
	cout << left << setw(4) << "No." << " | "
		 << left << setw(10) << "User ID" << " | "
		 << left << setw(15) << "Name" << " | "
		 << "Total reviews" << endl;
	for(int k = 0; k < user_count && k < 10; k++)
	{
		int i = idxs[k];
		if(count[i] == 0)
		{
			break;
		}
		cout << left << setw(4) << (k + 1) << ". "
		     << left << setw(10) << user_ID[i] << " | " 
			 << left << setw(15) << user_name[i] << " | " 
			 << count[i] << " reviews" << endl;
	}
}

void displayTop3UsersMostReviews()
{
	int count[max_user] = {0};
	for(int i = 0; i < review_count; i++)
	{
		int idx = find_user_id(review_user_ID[i]);
		if(idx != -1)
		{
			count[idx]++;
		}
	}
	
	int idxs[max_user];
	for(int i = 0; i < user_count; i++)
	{
		idxs[i] = i;
	}
	for(int i = 0; i < user_count - 1; i++)
	{
		for(int j = 0; j < user_count -1; j++)
		{
			if(count[idxs[j]] < count[idxs[j + 1]])
			{
				swap(idxs[j], idxs[j + 1]);
			}
		}
	}
	
	cout << "==========================================" << endl;
	cout << "Top 3 Users with Most Reviews" << endl;
	cout << "------------------------------------------" << endl;
	cout << left << setw(4) << "No." << " | "
		 << left << setw(10) << "User ID" << " | "
		 << left << setw(15) << "Name" << " | "
		 << "Total reviews" << endl;
	for(int k = 0; k < 3 && k < user_count; k++)
	{
		int i = idxs[k];
		if(count[i] == 0)
		{
			break;
		}
		cout << left << setw(4) << (k + 1) << ". "
		     << left << setw(10) << user_ID[i] << " | " 
			 << left << setw(15) << user_name[i] << " | " 
			 << count[i] << " reviews" << endl;
	}
}

void hotelRatingSummary()
{
	string hotel_list[200];
	int rating_total[200] = {0};
	int rating_count[200] = {0};
	int hotels = 0;
	
	for(int i = 0; i < review_count; i++)
	{
		string current_hotel = review_hotel_name[i];
		bool exists = false;
		int index = 0;
		
		for(int j = 0; j < hotels; j++)
		{
			if(hotel_list[j] == current_hotel)
			{
				exists = true;
				index = j;
				break;
			}
		}
		
		if(!exists)
		{
			hotel_list[hotels] = current_hotel;
			index = hotels;
			hotels++;
		}
		
		rating_total[index] += review_rating[i];
		rating_count[index]++;
	}
	
	cout << "==========Hotel Rating Summary=======" << endl;
	
	for(int i = 0; i < hotels; i++)
	{
		double average = (double)rating_total[i] / rating_count[i];
		
		cout << "Hotel: " << hotel_list[i] << endl;
		cout << "Average rating: " << average << endl;
		cout << "Total number of reviews: " << rating_count[i] << endl;
	}
	
	cout << "======================================" << endl;
}

void addNewReview(user_ID_input, rating_input, comment_input, hotel_input, user_count, review_count)
{
	if(!isUserIdExist(user_ID_input, user_ID, user_count))
	{
		string name;
		cout << "User ID not found. Please enter a new username: ";
		getline(cin >> ws, name);
		
		if(user_count < max_user)
		{
			string user_name_input, user_country_input, user_state_input, user_email_input;
			
			cout << "Enter your username: ";
			getline(cin, user_name_input);
			cout << "Enter your country: ";
			getline(cin, user_country_input);
			cout << "Enter your state: ";
			getline(cin, user_state_input);
			cout << "Enter your email: ";
			getline(cin, user_email_input);
			
			user_ID[user_count] = user_ID_input;
			user_name[user_count] = user_name_input;
			user_country[user_count] = user_country_input;
			user_state[user_count] = user_state_input;
			user_email[user_count] = user_email_input;
			user_count++;
			
			ofstream outFile("users.txt", ios::app);
			if(!outFile)
			{
				cerr << "Error: Could not open users.txt to write." << endl;
				return;
			}
			outFile << user_ID_input << "\t" << user_name_input << "\t" << user_country_input << "\t" << user_state_input << "\t" << user_email_input << endl;
			outFile.close();
		}
		else
		{
			cerr << "Error: Maximum number of users reached." << endl;
			return;
		}
		
		if(review_count < max_review)
		{
			review_user_ID[review_count] = user_ID_input;
			review_rating[review_count] = rating_input;
			review_statement[review_count] = comment_input;
			review_hotel_name[review_count] = hotel_input;
			review_count++;
			
			saveNewReview(user_ID_input, rating_input, comment_input, hotel_input);
		}
		else
		{
			cerr << "Error: Maximum number of reviews reached." << endl;
		}
	}
}

void sortUserByPoints()
{
	for(int i = 0; i < user_count - 1; i++)
	{
		for(int j = i + 1; j < user_count; j++)
		{
			if(user_point[j] > user_point[i])
			{
				int tempP = user_point[i];
				user_point[i] = user_point[j];
				user_point[j] = tempP;
				
				string tempID = user_ID[i];
				user_ID[i] = user_ID[j];
				user_ID[j] = tempID;
				
				string tempN = user_name[i];
				user_name[i] = user_name[j];
				user_name[j] = tempN;
				
				string tempC = user_category[i];
				user_category[i] = user_category[j];
				user_category[j] = tempC;
			}
		}
	}
}

void sortHotelByReview()
{
	string hotel_name[200];
	int hotel_review_count[200];
	int hotel_count = 0;
	
	for(int i = 0; i < review_count; i++)
	{
		string h = review_hotel_name[i];
		bool exists = false;
		int index = 0;
		
		for(int j = 0; i < hotel_count; j++)
		{
			if(hotel_name[j] == h)
			{
				exists = true;
				index = j;
				break;
			}
		}
		
		if(!exists)
		{
			hotel_name[hotel_count] = h;
			hotel_review_count[hotel_count] = 0;
			index = hotel_count;
			hotel_count++;
		}
		hotel_review_count[index]++;
	}
	
	for(int i = 0; i < hotel_count - 1; i++)
	{
		for(int j = i + 1; j < hotel_count; j++)
		{
			if(hotel_review_count[j] > hotel_review_count[i])
			{
				int temp = hotel_review_count[i];
				hotel_review_count[i] = hotel_review_count[j];
				hotel_review_count[j] = temp;
				
				string tempH = hotel_name[i];
				hotel_name[i] = hotel_name[j];
				hotel_name[j] = tempH;
			}
		}
	}
}

void searchKeyword()
{
	string keyword;
	cout << "Searching for keyword in comment: ";
	getline(cin, keyword);
	
	for(int i = 0; i < review_count; i++)
	{
		if(review_statement[i].find(keyword) != string::npos)
		{
			cout << "User ID: " << review_user_ID[i] << " | "
				 << "Hotel: " << review_hotel_name[i] << " | "
				 << "Comment: " << review_statement[i] << endl;
		}
	}
}

string userCategoryUpdate(int points)
{
	if(user_point >= 10000)
		return "Platinum";
	else if(user_point >= 5000)
		return "Gold";
	else if(user_point >= 1000)
		return "Silver";
	else
		return "Basic";
}

void updateUserMembership()
{
	for(int i = 0; i < user_count; i++)
	{
		string old_category = user_category[i];
		string new_category = userCategoryUpdate(user_point[i]);
		user_category[i] = new_category;
		
		if(old_category != new_category)
		{
			cout << "==================================" << endl;
			cout << "Membership Update Notice" << endl;
			cout << "----------------------------------" << endl;
			cout << "User: " << user_name[i] << endl;
			cout << "User ID: " << user_ID[i] << endl;
			cout << "Old category: " << old_category << endl;
			cout << "New category: " << new_category << endl;
			cout << "Congratulations on your upgrade!" << endl;
			cout << "==================================" << endl;
		}
	}
}

bool isUserIdExist(const string& userID, const string userID_Array[], int count)
{
	for(int i = 0; i < count; i++)
	{
		if(toLowercase(userID) == toLowercase(userID_Array[i]))
		{
			return true;
		}
	}
	return false;
}

void saveNewReview(const string& user_ID_input, int rating_input, const string& comment_input, const string& hotel_input)
{
	ofstream outFile("reviews.txt", ios::app);
	if(!outFile)
	{
		cerr << "Error: Could not open reviews.txt to write." << endl;
		return;
	}
	outFile << user_ID_input << "\t" << rating_input << "\t" << comment_input << "\t" << hotel_input << endl;
	outFile.close();
}

string toLowercase(const string& str) 
{
    string lowerStr = str;
    for(char c : lowerStr) 
	{
        c = tolower(c);
    }
    return lowerStr;
}

string find_user_id(const string& userid)
{
	for(int i = 0; i < user_count; i++)
	{
		if(user_ID[i] == userid)
		{
			return i;
		}
		return -1;
	}
}