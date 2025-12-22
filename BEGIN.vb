BEGIN
	DECLARE CONSTANT max_user = 100
	DECLARE CONSTANT max_review = 1000

	DECLARE STRING arrays for user_ID[max_user], user_name[max_user], user_country[max_user]
	DECLARE STRING arrays for user_state[max_user], user_email[max_user], user_category[max_user]
	DECLARE INTEGER arrays for user_point[max_user]

	DECLARE STRING arrays for review_user_ID[max_review], review_statement[max_review]
	DECLARE STRING arrays for review_hotel_name[max_review]
	DECLARE INTEGER arrays for review_rating[max_review]

    OUTPUT "This program is completed by: Lim Chuan Wen"
    OUTPUT "Date: 24th December 2025."
    
    DECLARE INTEGER user_count = loadUser()
    DECLARE INTEGER review_count = loadReview()
    DECLARE INTEGER original_review_count = review_count
    
    IF user_count == -1 OR review_count == -1 THEN
        OUTPUT "Error: Required files are missing. Please ensure all files exist."
        RETURN 1
    END IF
    
    OUTPUT "Users loaded: ", user_count
    OUTPUT "Reviews loaded: ", review_count
    
    INTEGER choice
    
    WHILE (TRUE)
        CALL displayMenu()
        OUTPUT "Please enter a choice: "
        INPUT choice
        
        WHILE choice < 1 OR choice > 14
            OUTPUT "Invalid choice! Please enter again!"
            OUTPUT "Please enter a choice: "
            INPUT choice
        END WHILE
        
        SWITCH choice
            CASE 1: 
                DECLARE STRING user_ID_input
				OUTPUT "Please enter an User ID: "
				INPUT user_ID_input
                CALL listReviewsByUser(review_count, user_ID_input)
                BREAK
                
            CASE 2: 
                DECLARE STRING hotel_name_input
                OUTPUT "Please enter a hotel name: "
				INPUT hotel_name_input
                CALL listReviewsByHotel(review_count, hotel_name_input)
                BREAK
                
            CASE 3: 
                CALL displayUserInfo(user_count)
                BREAK
                
            CASE 4: 
                DECLARE STRING hotel_name_input
                OUTPUT "Enter a hotel name: "
				INPUT hotel_name_input
                CALL displayPositiveReviews(review_count, hotel_name_input)
                BREAK
                
            CASE 5: 
                CALL displaySummary(user_count, review_count)
                BREAK
                
            CASE 6: 
                CALL displayUserByCategory(user_count)
                BREAK
                
            CASE 7: 
                CALL displayTopReviewerLeaderboard(review_count, user_count)
                BREAK
                
            CASE 8: 
                CALL displayTop3UsersMostReviews(review_count, user_count)
                BREAK
                
            CASE 9: 
                CALL hotelRatingSummary(review_count)
                BREAK
                
            CASE 10: 
                CALL addNewReview(user_count, review_count)
                BREAK
            CASE 11: 
                CALL sortUserByPoints(user_count)
                BREAK
                
            CASE 12: 
                CALL sortHotelByReview(review_count)
                BREAK
                
            CASE 13: 
                CALL searchKeyword(review_count)
                BREAK
                
        END SWITCH
        
        IF choice == 14 THEN
        	CALL saveNewUser(user_count)
        	CALL saveNewReview(review_count, original_review_count)
        	OUTPUT "Thank you for using TravelGo's Hotel Review & Membership System."
            OUTPUT "Exiting the program."
            BREAK
        END IF
    END WHILE
END

FUNCTION loadUser()
    OPEN "users.txt" FOR READING AS inFile
    
    IF inFile is not open THEN
        RETURN -1
    END IF
    
    DECLARE INTEGER count = 0
    DECLARE STRING line
    
    WHILE count < max_user AND READ line FROM inFile
    	IF line is empty THEN
            CONTINUE to next iteration
        END IF
        
        SET ss = stringstream(line)
        EXTRACT from ss until '\t' INTO user_ID[count]
        EXTRACT from ss until '\t' INTO user_name[count]
        EXTRACT from ss until '\t' INTO user_country[count]
        EXTRACT from ss until '\t' INTO user_state[count]
        EXTRACT from ss until '\t' INTO user_email[count]
        EXTRACT from ss until '\t' INTO user_category[count]
        EXTRACT from ss INTO user_point[count]
        
        IF extraction failed THEN
            BREAK WHILE LOOP
        END IF
        
        INCREMENT count
    END WHILE
    
    CLOSE inFile
    RETURN count
END FUNCTION

FUNCTION loadReview()
    OPEN "reviews.txt" FOR READING AS inFile
    
    IF inFile is not open THEN
        RETURN -1
    END IF
    
    DECLARE INTEGER count = 0
    DECLARE STRING line
    
    WHILE count < max_review AND READ line FROM inFile
    	IF line is empty THEN
            CONTINUE to next line
        END IF
        
        SET ss = stringstream(line)
        EXTRACT from ss until '\t' INTO review_user_ID[count]
        EXTRACT from ss INTO review_rating[count]
        IGNORE next character in ss
        EXTRACT from ss until '\t' INTO review_statement[count]
        EXTRACT from ss until end of line INTO review_hotel_name[count]
        
        IF extraction failed THEN
            BREAK WHILE LOOP
        END IF
        
        INCREMENT count
    END WHILE
    
    CLOSE inFile
    RETURN count
END FUNCTION


FUNCTION displayMenu()
	OUTPUT "======================================================="
    OUTPUT "Welcome to TravelGo's Hotel Review & Membership System!"
    OUTPUT "======================================================="
    OUTPUT "  1. Display all reviews by a user"
    OUTPUT "  2. Display all reviews for a hotel"
    OUTPUT "  3. Display complete user information"
    OUTPUT "  4. Display positive reviews (rating 4 or 5) for a hotel"
    OUTPUT "  5. Display summary of activities"
    OUTPUT "  6. Display users grouped by membership category"
    OUTPUT "  7. Top Reviewer Leaderboard"
    OUTPUT "  8. Display Top 3 users with most reviews"
    OUTPUT "  9. Display hotel rating summary"
    OUTPUT " 10. Add new review"
    OUTPUT " 11. Sort users by points"
    OUTPUT " 12. Sort hotels by number of reviews"
    OUTPUT " 13. Search for keyword in reviews"
    OUTPUT " 14. Exit the program"
    OUTPUT "======================================================="
END FUNCTION

FUNCTION listReviewsByUser(review_count, user_ID_input)
	DECLARE BOOLEAN found = FALSE
	
	FOR i = 0 TO review_count - 1
		IF CALL toLowerCase(review_user_ID[i]) == CALL toLowerCase(user_ID_input) THEN
			SET found = TRUE
            OUTPUT "--------------------------------------------------------"
            OUTPUT "Rating: ", review_rating[i]
            OUTPUT "Comment: ", review_statement[i]
            OUTPUT "Hotel Name: ", review_hotel_name[i]
        END IF
    END FOR
    
    IF found IS FALSE THEN
        OUTPUT "No reviews found for User ID: ", user_ID_input
    END IF
    
    OUTPUT "--------------------------------------------------------"
END FUNCTION

FUNCTION listReviewsByHotel(review_count, hotel_name_input)
	DECLARE BOOLEAN found = FALSE
	
	FOR i = 0 TO review_count - 1
		IF CALL toLowerCase(review_hotel_name[i]) EQUALS CALL toLowerCase(hotel_name_input) THEN
			SET found = TRUE
			OUTPUT "--------------------------------------------------------"
            OUTPUT "Rating: ", review_rating[i]
            OUTPUT "Comment: ", review_statement[i]
        END IF
    END FOR
    
    IF found IS FALSE THEN
        OUTPUT "No reviews found for ", hotel_name_input
    END IF
    
    OUTPUT "--------------------------------------------------------"
END FUNCTION

FUNCTION displayUserInfo(user_count)
	OUTPUT "=================================================================="
    OUTPUT "List of All User Information"
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "User ID | Username | Country | State | Email | Category | Point"
    OUTPUT ""
    
    FOR i = 0 TO user_count - 1
    	OUTPUT user_ID[i], " | ", 
               user_name[i], " | ", 
               user_country[i], " | ", 
               user_state[i], " | ", 
               user_email[i], " | ", 
               user_category[i], " | ", 
               user_point[i] 
    END FOR
    
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "Total number of user: ", user_count, " users"
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION displayPositiveReviews(review_count, hotel_name_input)
	DECLARE BOOLEAN found = FALSE
	
	OUTPUT "=================================================================="
    OUTPUT "List of Positive Reviews"
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "User ID | Rating | Comment"
    OUTPUT "------------------------------------------------------------------"
    
    FOR i = 0 TO review_count - 1
    	IF CALL toLowerCase(review_hotel_name[i]) == CALL toLowerCase(hotel_name_input) 
           AND review_rating[i] >= 4 THEN
           SET found = TRUE
           OUTPUT review_user_ID[i], " | ", review_rating[i], " | ", review_statement[i]  
        END IF
    END FOR
    
    IF found IS FALSE THEN
        OUTPUT "No positive reviews found for ", hotel_name_input
    END IF
    
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION displaySummary(user_count, review_count)
	DECLARE totalPoints = 0
	
	FOR i = 0 TO user_count - 1
		totalPoints = totalPoints + user_point[i]
    END FOR
    
    OUTPUT "=================================================================="
    OUTPUT "Total number of users: ", user_count
    OUTPUT "Total number of reviews: ", review_count
    OUTPUT "Total points awarded system-wide: ", totalPoints
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION displayUserByCategory(user_count)
	OUTPUT "========================== Platinum =========================="
    FOR i = 0 TO user_count - 1
        IF user_category[i] == "Platinum" THEN
            OUTPUT user_ID[i], " | ", user_name[i], " | ", user_country[i], 
                   " | ", user_state[i], " | ", user_email[i], " | ", user_point[i]
        END IF
    END FOR
    
    OUTPUT "============================ Gold ============================"
    FOR i = 0 TO user_count - 1
        IF user_category[i] == "Gold" THEN
            OUTPUT user_ID[i], " | ", user_name[i], " | ", user_country[i], 
                   " | ", user_state[i], " | ", user_email[i], " | ", user_point[i]
        END IF
    END FOR
    
    OUTPUT "=========================== Silver ==========================="
    FOR i = 0 TO user_count - 1
        IF user_category[i] == "Silver" THEN
            OUTPUT user_ID[i], " | ", user_name[i], " | ", user_country[i], 
                   " | ", user_state[i], " | ", user_email[i], " | ", user_point[i]
        END IF
    END FOR
    
    OUTPUT "=========================== Basic ============================"
    FOR i = 0 TO user_count - 1
        IF user_category[i] == "Basic" THEN
            OUTPUT user_ID[i], " | ", user_name[i], " | ", user_country[i], 
                   " | ", user_state[i], " | ", user_email[i], " | ", user_point[i]
        END IF
    END FOR
END FUNCTION

FUNCTION displayTopReviewerLeaderboard(review_count, user_count)
	DECLARE INTEGER count[max_user]
	
	FOR i = 0 TO user_count - 1
        count[i] = 0
    END FOR
    
    FOR i = 0 TO review_count - 1
    	index = CALL find_user_id(review_user_ID[i], user_count)
        
        IF index != -1 THEN
            INCREMENT count[index]
        END IF
    END FOR
    
    DECLARE INTEGER idxs[max_user]
    
    FOR i = 0 TO user_count - 1
        idxs[i] = i
    END FOR
    
    FOR i = 0 TO user_count - 2
        FOR j = 0 TO user_count - 2
            IF count[idxs[j]] < count[idxs[j + 1]] THEN
                temp = idxs[j]
                idxs[j] = idxs[j + 1]
                idxs[j + 1] = temp
            END IF
        END FOR
    END FOR
    
    OUTPUT "=================================================================="
    OUTPUT "Top Reviewer Leaderboard"
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "No. | User ID | Name | Total reviews"
    
    FOR k = 0 TO (user_count - 1) AND k < 10
        actual_index = idxs[k]
        
        IF count[actual_index] == 0 THEN
            BREAK
        END IF
        
        OUTPUT (k + 1), " | ", user_ID[actual_index], " | ", 
               user_name[actual_index], " | ", count[actual_index], " reviews"
    END FOR
    
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION displayTop3UsersMostReviews(review_count, user_count)
	DECLARE INTEGER count[max_user] initialized to 0
	
	FOR i = 0 TO review_count - 1
        index = CALL find_user_id(review_user_ID[i], user_count)
        
        IF index != -1 THEN
            INCREMENT count[index]
        END IF
    END FOR
    
    DECLARE INTEGER idxs[max_user]
    FOR i = 0 TO user_count - 1
        idxs[i] = i
    END FOR
    
    FOR i = 0 TO user_count - 2
        FOR j = 0 TO user_count - 2
            IF count[idxs[j]] < count[idxs[j + 1]] THEN
                SWAP idxs[j] AND idxs[j + 1]
            END IF
        END FOR
    END FOR
    
    OUTPUT "=================================================================="
    OUTPUT "Top 3 Users with Most Reviews"
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "No. | User ID | Name | Total reviews"
    
    FOR k = 0 TO 2 AND k < user_count
        DECLARE INTEGER actual_index = idxs[k]
        IF count[actual_index] == 0 THEN
            BREAK
        END IF
        
        OUTPUT (k + 1), " | ", user_ID[actual_index], " | ", 
               user_name[actual_index], " | ", count[actual_index], " reviews"
    END FOR
    
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION hotelRatingSummary(review_count)
	DECLARE CONSTANT max_hotel = 200
    DECLARE STRING hotelList[max_hotel]
    DECLARE INTEGER rating_total[max_hotel]
    DECLARE INTEGER rating_count[max_hotel]
    DECLARE INTEGER hotels = 0
    
    FOR i = 0 TO max_hotel - 1
        rating_total[i] = 0
        rating_count[i] = 0
    END FOR
    
    FOR i = 0 TO review_count - 1
        SET currentHotel = review_hotel_name[i]
        DECLARE BOOLEAN found = FALSE
        DECLARE INTEGER index = 0
        
        FOR j = 0 TO hotels_found - 1
            IF hotelList[j] == currentHotel THEN
                found = TRUE
                index = j
                BREAK
            END IF
        END FOR
        
        IF found IS FALSE THEN
            hotelList[hotels] = currentHotel
            index = hotels
            INCREMENT hotels
        END IF
        
        rating_total[index] = rating_total[index] + review_rating[i]
        rating_count[index] = rating_count[index] + 1
    END FOR
    
    OUTPUT "=================================================================="
    OUTPUT "Hotel Rating Summary"

    FOR i = 0 TO hotels_found - 1
        DECLARE DOUBLE average = 0.0
        
        IF rating_count[i] > 0 THEN
            average = rating_total[i] / rating_count[i]
        END IF

        OUTPUT "--------------------------------------------------------------"
        OUTPUT "Hotel: ", hotelList[i]
        OUTPUT "Total number of reviews: ", rating_count[i]
        OUTPUT "Average rating: ", FORMAT(average, 2 decimal places)
    END FOR
    
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION addNewReview(user_count, REF review_count)
	DECLARE STRING uid, reviewText, hotelName
	DECLARE INTEGER rating
	
	OUTPUT "Enter User ID: "
    INPUT uid
    
    DECLARE INTEGER userIndex = -1
    FOR i = 0 TO user_count - 1
        IF user_ID[i] == uid THEN
            userIndex = i
            BREAK
        END IF
    END FOR
    
    IF userIndex == -1 THEN
        OUTPUT "User not found!"
        RETURN
    END IF
    
    OUTPUT "Enter Rating (1 to 5): "
    INPUT rating
    
    WHILE rating < 1 OR rating > 5
        OUTPUT "Invalid rating! Please enter rating (1 to 5): "
        INPUT rating
    END WHILE
    CLEAR_BUFFER
    
    OUTPUT "Enter Review Statement: "
    INPUT reviewText

    OUTPUT "Enter Hotel Name: "
    INPUT hotelName
    
    review_user_ID[review_count] = uid
    review_rating[review_count] = rating
    review_statement[review_count] = reviewText
    review_hotel_name[review_count] = hotelName
    
    DECLARE INTEGER earnedPoints = CALL calculateReviewPoints(reviewText)
    
    DECLARE INTEGER oldPoints = user_point[userIndex]
    DECLARE STRING oldMembership = user_category[userIndex]
    
    user_point[userIndex] = user_point[userIndex] + earnedPoints
    user_category[userIndex] = CALL userCategoryUpdate(user_point[userIndex])
    
    INCREMENT review_count
    
    OUTPUT "Review added successfully!"
    OUTPUT "Points earned: ", earnedPoints
    
    IF oldMembership NOT EQUALS user_category[userIndex] THEN
        OUTPUT "Membership upgraded from ", oldMembership, " to ", user_category[userIndex], "!"
    END IF
END FUNCTION

FUNCTION sortUserByPoints(user_count)
	FOR i = 0 TO user_count - 2
		FOR j = i + 1 TO user_count - 1
			IF user_point[j] > user_point[i] THEN
				tempPoint = user_point[i]
                user_point[i] = user_point[j]
                user_point[j] = tempPoint
                
                tempID = user_ID[i]
                user_ID[i] = user_ID[j]
                user_ID[j] = tempID
                
                tempName = user_name[i]
                user_name[i] = user_name[j]
                user_name[j] = tempName
                
                tempCategory = user_category[i]
                user_category[i] = user_category[j]
                user_category[j] = tempCategory
                
                tempCountry = user_country[i]
                user_country[i] = user_country[j]
                user_country[j] = tempCountry
                
                tempState = user_state[i]
                user_state[i] = user_state[j]
                user_state[j] = tempState
                
                tempEmail = user_email[i]
                user_email[i] = user_email[j]
                user_email[j] = tempEmail
            END IF
        END FOR
    END FOR
    
    OUTPUT "=================================================================="
    OUTPUT "Sorted Users by Points"
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "No. | User ID | Username | Country | State | Email | Point | Category"
    
    FOR k = 0 TO user_count - 1
        OUTPUT (k + 1), user_ID[k], user_name[k], user_country[k], 
               user_state[k], user_email[k], user_point[k], user_category[k]
    END FOR
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION sortHotelByReview(review_count)
	DECLARE STRING hotel_name[200]
    DECLARE INTEGER hotel_review_count[200]
    DECLARE INTEGER hotel_count = 0
    
    FOR i = 0 TO review_count - 1
        SET STRING h = review_hotel_name[i]
        DECLARE BOOLEAN exists = FALSE
        DECLARE INTEGER index = 0
        
        FOR j = 0 TO hotel_count - 1
            IF hotel_name[j] == h THEN
                exists = TRUE
                index = j
                BREAK
            END IF
        END FOR
        
        IF exists IS FALSE THEN
            hotel_name[hotel_count] = current_h
            hotel_review_count[hotel_count] = 0
            index = hotel_count
            INCREMENT hotel_count
        END IF
        
        INCREMENT hotel_review_count[index]
    END FOR
    
    FOR i = 0 TO hotel_count - 2
        FOR j = i + 1 TO hotel_count - 1
            IF hotel_review_count[j] > hotel_review_count[i] THEN
                SET INTEGER temp = hotel_review_count[i]
                hotel_review_count[i] = hotel_review_count[j]
                hotel_review_count[j] = temp
                
                SET STRING tempH = hotel_name[i]
                hotel_name[i] = hotel_name[j]
                hotel_name[j] = tempH
            END IF
        END FOR
    END FOR
    
    OUTPUT "=================================================================="
    OUTPUT "Sorted Hotels by Reviews"
    OUTPUT "------------------------------------------------------------------"
    OUTPUT "No. | Hotel name | Number of hotel reviews"
    
    FOR k = 0 TO hotel_count - 1
        OUTPUT (k + 1), hotel_name[k], hotel_review_count[k]
    END FOR
    OUTPUT "=================================================================="
END FUNCTION

FUNCTION searchKeyword(review_count)
	DECLARE STRING keyword
	OUTPUT "=========================================================="
    OUTPUT "Searching for keyword in comment: "
    CLEAR_BUFFER
    INPUT keyword
    OUTPUT "----------------------------------------------------------"
    
    DECLARE BOOLEAN found = FALSE
    FOR i = 0 TO review_count - 1
        SET current_statement = CALL toLowerCase(review_statement[i])
        SET search_term = CALL toLowerCase(keyword)
        IF search_term IS FOUND WITHIN current_statement THEN
            SET found = TRUE
            OUTPUT "User ID: ", review_user_ID[i], 
                   " | Hotel: ", review_hotel_name[i], 
                   " | Rating: ", review_rating[i], 
                   " | Comment: ", review_statement[i] 
        END IF
    END FOR
    
    IF found IS FALSE THEN
        OUTPUT "Sorry, no such keyword found in reviews."
    END IF
    
    OUTPUT "=========================================================="
END FUNCTION

FUNCTION userCategoryUpdate(points)
	IF points >= 10000 THEN
        RETURN "Platinum"
    ELSE IF points >= 5000 THEN
        RETURN "Gold"
    ELSE IF points >= 1000 THEN
        RETURN "Silver"
    ELSE
        RETURN "Basic" 
    END IF
END FUNCTION

FUNCTION isUserIdExists(user_ID_input, user_ID_array[], user_count)
	FOR i = 0 TO user_count - 1
		IF user_ID_input == user_ID_array[i] THEN
			RETURN TRUE
        END IF
    END FOR
    RETURN FALSE
END FUNCTION

FUNCTION saveNewUser(user_count)
	OPEN "users.txt" FOR WRITING AS outFile
	
	IF outFile is not open THEN
        OUTPUT "Error: Could not open users.txt to write."
        RETURN
    END IF
    
    FOR i = 0 TO user_count - 1
    	WRITE TO outFile:
            user_ID[i] AND TAB AND
            user_name[i] AND TAB AND
            user_country[i] AND TAB AND
            user_state[i] AND TAB AND
            user_email[i] AND TAB AND
            user_category[i] AND TAB AND
            user_point[i] AND NEWLINE
    END FOR
    CLOSE outFile
END FUNCTION

FUNCTION saveNewReview(review_count, original_review_count)
	OPEN "reviews.txt" FOR APPENDING AS outFile
	
	IF outFile is not open THEN
        OUTPUT "Error: Could not open reviews.txt to write."
        RETURN
    END IF
    
    FOR i = original_review_count TO review_count - 1
    	WRITE TO outFile:
            review_user_ID[i] AND TAB AND
            review_rating[i] AND TAB AND
            review_statement[i] AND TAB AND
            review_hotel_name[i] AND NEWLINE
    END FOR
    CLOSE outFile
END FUNCTION

FUNCTION find_user_id(review_user_ID, user_count)
	FOR i = 0 TO user_count - 1
		IF CALL toLowerCase(user_ID[i]) == CALL toLowerCase(review_user_ID) THEN
			RETURN i
        END IF
    END FOR
    RETURN -1
END FUNCTION

FUNCTION calculateReviewPoints(reviewText)
	DECLARE INTEGER points = 100
	DECLARE INTEGER wordCount = CALL countWords(reviewText)
	
	IF wordCount > 50 THEN
        points = points + 10
    END IF
    
    RETURN points
END FUNCTION

FUNCTION countWords(text)
	DECLARE INTEGER count = 0
    DECLARE BOOLEAN inWord = FALSE
    
    FOR i = 0 TO length(text) - 1
    	IF text[i] IS NOT EQUAL TO ' ' THEN
    		IF inWord IS FALSE THEN
                inWord = TRUE 
                INCREMENT count  
            END IF
        ELSE
            inWord = FALSE
        END IF
    END FOR
    
    RETURN count
END FUNCTION

FUNCTION toLowerCase(str)
	FOR i = 0 TO length(str) - 1
		str[i] = CALL built_in_lowercase_function(str[i])
    END FOR
    
    RETURN str
END FUNCTION