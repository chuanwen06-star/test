#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

// Declaration and initialisation for the maximum number of user and reviews
const int max_user = 100;
const int max_review = 1000;

// Declaration and initialization of arrays for user ID, username, country, state, email, category and point from "users.txt"
string user_ID[max_user];
string user_name[max_user];
string user_country[max_user];
string user_state[max_user];
string user_email[max_user];
string user_category[max_user];
int user_point[max_user];

// Declaration and initialization of arrays for user ID, rating, statement and hotel from "reviews.txt"
string review_user_ID[max_review];
int review_rating[max_review];
string review_statement[max_review];
string review_hotel_name[max_review];

// Function prototypes for all functions in this program
int loadUser();
int loadReview();
void displayMenu();
void listReviewsByUser(int, string);
void listReviewsByHotel(int, string);
void displayUserInfo(int);
void displayPositiveReviews(int, string);
void displaySummary(int, int);
void displayUserByCategory(int);
void displayTopReviewerLeaderboard(int, int);
void displayTop3UsersMostReviews(int, int);
void hotelRatingSummary(int);
void addNewReview(int, int);
void sortUserByPoints(int);
void sortHotelByReview(int);
void searchKeyword(int);
string userCategoryUpdate(int);
bool isUserIdExist(string, string[], int);
void saveNewUser(int);
void saveNewReview(int);
int find_user_id(string, int);
int calculateReviewPoints(string);
int countWords(string);
string toLowerCase(string);

int main()
{
	cout << "This program is completed by: Lim Chuan Wen\n";
	cout << "Date: 24th December 2025.\n\n";
	
	// Initializes and calls functions to load data from all two text files
	int user_count = loadUser();
	int review_count = loadReview();
	
	if(user_count == -1 || review_count == -1)
	{
		cout << "Error: Required files are missing. Please ensure all files exist." << endl;
		return 1;
	}
	
	cout << "Users loaded: " << user_count << endl;
	cout << "Reviews loaded: " << review_count << endl << endl;

	int choice;
	
	while(true)
	{
		displayMenu(); // Call function displayMenu() to display menu
		cout << "Please enter a choice: "; // User enter choice
		cin >> choice;
		while(choice < 1 || choice > 14) // If input is invalid (not number 1-14), ask the user to enter choice again
		{
			cout << "Invalid choice! Please enter again!" << endl;
			cout << "Please enter a choice: ";
			cin >> choice;
		}
		switch(choice)
		{
			case 1: // User have chosen to list reviews by user
				{
					string user_ID_input;
					cout << "Please enter an User ID: "; // User need to enter user ID
					cin >> user_ID_input;
					listReviewsByUser(review_count, user_ID_input);
					break;
				}
			case 2: // User have chosen to list reviews by hotel
				{
					string hotel_name_input;
					cout << "Please enter a hotel name: "; // User need to enter hotel name
					cin.ignore();
					getline(cin, hotel_name_input);
					listReviewsByHotel(review_count, hotel_name_input);
					break;
				}
			case 3: // User have chosen to display all user informations
				{
					displayUserInfo(user_count);
					break;
				}
			case 4: // User have chosen to display positive reviews for a hotel
				{
					string hotel_name_input;
					cout << "Enter a hotel name: "; // User need to enter hotel name
					cin.ignore();
					getline(cin, hotel_name_input);
					displayPositiveReviews(review_count, hotel_name_input);
					break;
				}
			case 5: // User have chosen to display summary
				{
					displaySummary(user_count, review_count);
					break;
				}
			case 6: // User have chosen to display all users by membership category
				{
					displayUserByCategory(user_count);
					break;
				}
			case 7: // User have chosen to display top reviewer leaderboard
				{
					displayTopReviewerLeaderboard(review_count, user_count);
					break;
				}
			case 8: // User have chosen to display top 3 users with most reviews
				{
					displayTop3UsersMostReviews(review_count, user_count);
					break;
				}
			case 9: // User have chosen to display hotel rating summary
				{
					hotelRatingSummary(review_count);
					break;
				}
			case 10: // User have chosen to add new review to the users that already exist in files
				{
					addNewReview(user_count, review_count);
					cout << "=======================================================" << endl;
            		cout << "Saving the review..." << endl;
            		cout << "The review has been successfully added!" << endl;
            		break;
				}
			case 11: //User have chosen to sort users by points and display users
				{
					sortUserByPoints(user_count);
					break;
				}
			case 12: // User have chosen to sort hotel by review count and display hotel
				{
					sortHotelByReview(review_count);
					break;
				}
			case 13: // User have chosen to search for some keyword in the review comments
				{
					searchKeyword(review_count);
					break;
				}
			case 14: // User have chosen to exit the program
				{
					cout << "Thank you for using TravelGo's Hotel Review & Membership System." << endl;
					cout << "Exiting the program." << endl;
					break;
				}
		}
		
		char returnChoice; // User will be asked either want to return to the main menu or exit the program
		cout << "Do you want to return to the main menu? (Y/N) ";
		cin >> returnChoice;
		cout << "=======================================================" << endl;
		if(returnChoice != 'Y' && returnChoice != 'y')
		{
			saveNewUser(user_count);
			saveNewReview(review_count);
			cout << "Thank you for using TravelGo's Hotel Review & Membership System." << endl;
			cout << "Exiting the program." << endl;
			break;
		}
	}
	return 0;
}

// This function will read user ID, username, country, state, email, category and point from "users.txt"
int loadUser()
{
	ifstream inFile("users.txt");
	if(!inFile)
	{
		return -1;
	}
	
	int count = 0;
	string line;
	
	while(count < max_user && getline(inFile, line))
	{
		if(line.empty())
			continue;
		
		stringstream ss(line);
		getline(ss, user_ID[count], '\t');
		getline(ss, user_name[count], '\t');
		getline(ss, user_country[count], '\t');
		getline(ss, user_state[count], '\t');
		getline(ss, user_email[count], '\t');
		getline(ss, user_category[count], '\t');
		ss >> user_point[count];
		if(inFile.fail())
			break;
		count++;
	}
	inFile.close();
	return count;
}

// This function will read user ID, rating, statement and hotel from "reviews.txt"
int loadReview()
{
	ifstream inFile("reviews.txt");
	if(!inFile)
	{
		return -1;
	}
	
	int count = 0;
	string line;
	while(count < max_review && getline(inFile, line))
	{
		if(line.empty())
			continue;
		stringstream ss(line);
		getline(ss, review_user_ID[count], '\t');
		ss >> review_rating[count];
		ss.ignore();
		getline(ss, review_statement[count], '\t');
		getline(ss, review_hotel_name[count]);
		
		if(inFile.fail())
			break;
			
		count++;
	}
	inFile.close();
	return count;
}

// This function will display menu to the user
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

// This function will display the review list of a specific user
void listReviewsByUser(int review_count, string user_ID_input)
{
	bool found = false;
	for(int i = 0; i < review_count; i++)
	{
		if(toLowerCase(review_user_ID[i]) == toLowerCase(user_ID_input))
		{
			found = true;
			cout << "-------------------------------------------------------" << endl;
			cout << "Rating: " << review_rating[i] << endl;
			cout << "Comment: " << review_statement[i] << endl;
			cout << "Hotel Name: " << review_hotel_name[i] << endl;
		}
	}
	if(!found)
		{
			cout << "No reviews found for User ID: " << user_ID_input << endl;
		}
	cout << "-------------------------------------------------------" << endl;
}

// This function will display review list of a specific hotel
void listReviewsByHotel(int review_count, string hotel_name_input)
{
	bool found = false;
	for(int i = 0; i < review_count; i++)
	{
		if(toLowerCase(review_hotel_name[i]) == toLowerCase(hotel_name_input))
		{
			found = true;
			cout << "-------------------------------------------------------" << endl;
			cout << review_statement[i] << endl;
		}
	}
	if(!found)
		{
			cout << "No reviews found for " << hotel_name_input << endl;
		}
	cout << "-------------------------------------------------------" << endl;
}

// This function will display all the users' information in the file
void displayUserInfo(int user_count)
{
	cout << "=======================================================" << endl;
	cout << "List of All User Information" << endl;
	cout << "-------------------------------------------------------" << endl;
	cout << left << setw(10) << "User ID" << " | " 
		 << left << setw(15) << "Username" << " | " 
		 << left << setw(10) << "Country" << " | " 
		 << left << setw(20) << "State" << " | " 
		 << left << setw(25) << "Email" << " | " 
		 << left << setw(10) << "Category" << " | " 
		 << "Point" << endl;
	cout << "-------------------------------------------------------" << endl;
	for(int i = 0; i < user_count; i++)
	{
		cout << left << setw(10) << user_ID[i] << " | " 
		 	 << left << setw(15) << user_name[i] << " | " 
		 	 << left << setw(10) << user_country[i] << " | " 
		 	 << left << setw(20) << user_state[i] << " | " 
		 	 << left << setw(25) << user_email[i] << " | " 
		 	 << left << setw(10) << user_category[i] << " | " 
		 	 << user_point[i] << endl;
	}
	cout << "-------------------------------------------------------" << endl;
	cout << "Total number of user: " << user_count << " users" << endl;
	cout << "=======================================================" << endl;
}

// This function will display the list of positive reviews (rating with 4 and 5) of a specific hotel
void displayPositiveReviews(int review_count, string hotel_name_input)
{
	bool found = false;
	cout << "=======================================================" << endl;
	cout << "List of Positive Reviews" << endl;
	cout << "-------------------------------------------------------" << endl;
	cout << left << setw(10) << "User ID" << " | "
		 << left << setw(6) << "Rating" << " | "
		 << "Comment" << endl;
	cout << "-------------------------------------------------------" << endl;
	for(int i = 0; i < review_count; i++)
	{
		if(review_hotel_name[i] == hotel_name_input && review_rating[i] >= 4)
		{
			found = true;
			cout << left << setw(10) << review_user_ID[i] << " | "
		 		 << left << setw(6) << review_rating[i] << " | "
		         << review_statement[i] << endl;
		}
	}
	if(!found)
	{
		cout << "No reviews found for " << hotel_name_input << endl;
	}
	cout << "=======================================================" << endl;
}

// This function will display total number of users, reviews and points awarded system-wide
void displaySummary(int user_count, int review_count)
{
	int totalPoints = 0;
	for(int i = 0; i < user_count; i++)
	{
		totalPoints += user_point[i];
	}
	cout << "=======================================================" << endl;
	cout << "Total number of users: " << user_count << endl;
	cout << "Total number of reviews: " << review_count << endl;
	cout << "Total points awarded system-wide: " << totalPoints << endl;
	cout << "=======================================================" << endl;
}

// This function will display all users according to their membership category
void displayUserByCategory(int user_count)
{
	cout << "=======================================================" << endl;
	cout << "======================Platinum=========================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Platinum")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(20) << user_state[i] << " | " 
		 	 	 << left << setw(25) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "========================Gold===========================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Gold")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(20) << user_state[i] << " | " 
		 	 	 << left << setw(25) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "=======================Silver==========================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Silver")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(20) << user_state[i] << " | " 
		 	 	 << left << setw(25) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "========================Basic==========================" << endl;
	for(int i = 0; i < user_count; i++)
	{
		if(user_category[i] == "Basic")
		{
			cout << left << setw(10) << user_ID[i] << " | " 
		 	 	 << left << setw(15) << user_name[i] << " | " 
		 	 	 << left << setw(10) << user_country[i] << " | " 
		 	 	 << left << setw(20) << user_state[i] << " | " 
		 	 	 << left << setw(25) << user_email[i] << " | "  
		 	 	 << user_point[i] << endl;
		}
	}
	cout << "=======================================================" << endl;
}

// This function will display top reviewer leaderboard
void displayTopReviewerLeaderboard(int review_count, int user_count)
{
	int count[max_user];
	
	for(int i = 0; i < user_count; i++)
	{
		count[i] = 0;
	}
	
	for(int i = 0; i < review_count; i++)
	{
		int idx = find_user_id(review_user_ID[i], user_count);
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
				int temp = idxs[j];
				idxs[j] = idxs[j + 1];
				idxs[j + 1] = temp;
			}
		}
	}
	
	cout << "=======================================================" << endl;
	cout << "Top Reviewer Leaderboard" << endl;
	cout << "-------------------------------------------------------" << endl;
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
		cout << left << setw(4) << (k + 1) << " | "
		     << left << setw(10) << user_ID[i] << " | " 
			 << left << setw(15) << user_name[i] << " | " 
			 << count[i] << " reviews" << endl;
	}
	cout << "=======================================================" << endl;
}

// This function will display top 3 user with most reviews
void displayTop3UsersMostReviews(int review_count, int user_count)
{
	int count[max_user] = {0};
	for(int i = 0; i < review_count; i++)
	{
		int idx = find_user_id(review_user_ID[i], user_count);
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
	
	cout << "=======================================================" << endl;
	cout << "Top 3 Users with Most Reviews" << endl;
	cout << "-------------------------------------------------------" << endl;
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
		cout << left << setw(4) << (k + 1) << " | "
		     << left << setw(10) << user_ID[i] << " | " 
			 << left << setw(15) << user_name[i] << " | " 
			 << count[i] << " reviews" << endl;
	}
	cout << "=======================================================" << endl;
}

// This function will display all hotels' average rating and total reviews
void hotelRatingSummary(int review_count)
{
	const int max_hotel = 200;
	string hotelList[max_hotel];
	int rating_total[max_hotel];
	int rating_count[max_hotel];
	int hotels = 0;
	
	for(int i = 0; i < max_hotel; i++)
	{
		rating_total[i] = 0;
		rating_count[i] = 0;
	}
	
	for(int i = 0; i < review_count; i++)
	{
		
		string currentHotel = review_hotel_name[i];
		bool found = false;
		int index = 0;
		
		for(int j = 0;j < hotels; j++)
		{
			if(hotelList[j] == currentHotel)
			{
				found = true;
				index = j;
				break;
			}
		}
		
		if(!found)
		{
			hotelList[hotels] = currentHotel;
			index = hotels;
			hotels++;
		}
		
		rating_total[index] += review_rating[i];
		rating_count[index]++;
	}
	
	cout << "=======================================================" << endl;
	cout << "Hotel Rating Summary" << endl;
	
	for(int i = 0; i < hotels; i++)
	{
		double average = 0.0;
		cout << fixed << setprecision(2);
		if(rating_count[i] > 0)
		{
			average = static_cast<double>(rating_total[i]) / rating_count[i];
		}
		cout << "-------------------------------------------------------" << endl;
		cout << "Hotel: " << hotelList[i] << endl;
		cout << "Total number of reviews: " << rating_count[i] << endl;
		cout << "Average rating: " << average << endl;
	}
	cout << "=======================================================" << endl;
}

// This function will add new review to the user that have already exists
void addNewReview(int review_count, int user_count)
{
    string uid, reviewText, hotelName;
    int rating;

    cout << "Enter User ID: ";
    cin >> uid;

    int userIndex = -1;
    for (int i = 0; i < user_count; i++) 
	{
        if (user_ID[i] == uid) 
		{
            userIndex = i;
            break;
        }
    }

    if (userIndex == -1) 
	{
        cout << "User not found!" << endl;
        return;
    }

    cout << "Enter Rating (1 to 5): ";
    cin >> rating;
    cin.ignore();

    cout << "Enter Review Statement: ";
    getline(cin, reviewText);

    cout << "Enter Hotel Name: ";
    getline(cin, hotelName);

    review_user_ID[review_count] = uid;
    review_rating[review_count] = rating;
    review_statement[review_count] = reviewText;
    review_hotel_name[review_count] = hotelName;
    review_count++;

    int earnedPoints = calculateReviewPoints(reviewText);

    int oldPoints = user_point[userIndex];
    string oldMembership = user_category[userIndex];

    user_point[userIndex] += earnedPoints;
    user_category[userIndex] = userCategoryUpdate(user_point[userIndex]);

    cout << "Review added successfully!" << endl;
    cout << "Points earned: " << earnedPoints << endl;

    if (oldMembership != user_category[userIndex]) 
	{
        cout << "Membership upgraded from "
             << oldMembership << " to "
             << user_category[userIndex] << "!" << endl;
    }
}

// This function will sort user by the points from high to low
void sortUserByPoints(int user_count)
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
	
	cout << "=======================================================" << endl;
	cout << "Sorted Users by Points" << endl;
	cout << "-------------------------------------------------------" << endl;
	for(int k = 0; k < user_count; k++)
	{
		cout << left << setw(4) << k + 1
			 << left << setw(10) << user_ID[k]
			 << left << setw(20) << user_name[k]
			 << left << setw(10) << user_point[k]
			 << left << user_category[k] << endl;
	}
	cout << "=======================================================" << endl;
}

// This function will sort hotel by the total number of reviews
void sortHotelByReview(int review_count)
{
	string hotel_name[200];
	int hotel_review_count[200];
	int hotel_count = 0;
	
	for(int i = 0; i < review_count; i++)
	{
		string h = review_hotel_name[i];
		bool exists = false;
		int index = 0;
		
		for(int j = 0; j < hotel_count; j++)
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
	
	cout << "=======================================================" << endl;
	cout << "Sorted Hotels by Reviews" << endl;
	cout << "-------------------------------------------------------" << endl;
	for(int k = 0; k < hotel_count; k++)
	{
		cout << left << setw(4) << k + 1
			 << left << setw(25) << hotel_name[k]
			 << left << hotel_review_count[k] << endl;
	}
	cout << "=======================================================" << endl;
}

// This function allows users to search for any keywords in the review's comments
void searchKeyword(int review_count)
{
	string keyword;
	cout << "=======================================================" << endl;
	cout << "Searching for keyword in comment: ";
	cin.ignore();
	getline(cin, keyword);
	cout << "-------------------------------------------------------" << endl;
	
	for(int i = 0; i < review_count; i++)
	{
		if(toLowerCase(review_statement[i]).find(toLowerCase(keyword)) != string::npos)
		{
			cout << "User ID: " << review_user_ID[i] << " | "
				 << "Hotel: " << review_hotel_name[i] << " | "
				 << "Comment: " << review_statement[i] << endl;
		}
	}
	cout << "=======================================================" << endl;
}

// This function is used to update user category if the category have changed 
string userCategoryUpdate(int points)
{
	if(points >= 10000)
		return "Platinum";
	else if(points >= 5000)
		return "Gold";
	else if(points >= 1000)
		return "Silver";
	else
		return "Basic";
}

// This function is used to confirm the user ID is existed or not
bool isUserIdExist(string user_ID_input, string user_ID[], int user_count)
{
	for(int i = 0; i < user_count; i++)
	{
		if(user_ID_input == user_ID[i])
		{
			return true;
		}
	}
	return false;
}

// This function is used to save new user's point into "users.txt"
void saveNewUser(int user_count)
{
	ofstream outFile("users.txt");
	if(!outFile)
	{
		cerr << "Error: Could not open users.txt to write." << endl;
		return;
	}
	
	for(int i = 0; i < user_count; i++)
	{
		outFile << user_ID[i] << "\t"
                << user_name[i] << "\t"
             	<< user_country[i] << "\t"
             	<< user_state[i] << "\t"
             	<< user_email[i] << "\t"
             	<< user_category[i] << "\t"
             	<< user_point[i] << endl;
	}
	outFile.close();
}

// This function is used to save new review into "reviews.txt"
void saveNewReview(int review_count)
{
	ofstream outFile("reviews.txt");
	if(!outFile)
	{
		cerr << "Error: Could not open reviews.txt to write." << endl;
		return;
	}
	
	for(int i = 0; i < review_count; i++)
	{
		outFile << review_user_ID[i] << "\t"
                << review_rating[i] << "\t"
             	<< review_statement[i] << "\t"
             	<< review_hotel_name[i] << endl;
	}
	outFile.close();
}

// This function is used to find user ID
int find_user_id(string review_user_ID, int user_count)
{
	for(int i = 0; i < user_count; i++)
	{
		if(toLowerCase(user_ID[i]) == toLowerCase(review_user_ID))
		{
			return i;
		}
	}
	return -1;
}

// This function is used to calculate the total points for new review to upgrade the user's points
int calculateReviewPoints(string reviewText)
{
    int points = 100;
    int wordCount = countWords(reviewText);

    if (wordCount > 50)
        points += 10;

    return points;
}

// This function is used to calculate the total words in a new review comment
int countWords(string text)
{
    int count = 0;
    bool inWord = false;

    for (int i = 0; i < text.length(); i++) 
	{
        if (text[i] != ' ' && !inWord) 
		{
            inWord = true;
            count++;
        }
        else if (text[i] == ' ') 
		{
            inWord = false;
        }
    }
    return count;
}

// This function is used to keep also input word and the related word to be in lower case so that there won't be any error due to case sensitive
string toLowerCase(string str)
{
    for (int i = 0; i < str.length(); i++)
    {
        str[i] = tolower(str[i]);
    }
    return str;
}