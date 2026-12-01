#include <iostream>
#include <vector>
#include <string>

bool search_word_hori(const std::string& word, const std::vector<std::string>& grid, int& found_row, int& found_col){
	int cols = grid[0].size();
	int rows = grid.size(); 
	int word_pos = 0;
	bool matches = true;
	bool found = false;
	//horizontal search first
	for(int row = 0; row < rows && found == false; row++){
		for(int col = 0; col + word.size() <= cols && found == false; col++){
			word_pos = 0;
			matches = true;
			while(word_pos < word.size() && matches == true){
				if(grid[row][col + word_pos] != word[word_pos]){
					matches = false;
				}
			word_pos++;
			}
			if(matches == true){
				found = true;
				found_row = row;
				found_col = col;
			}
		}
	}
	return found;
	//vertical search next
}

bool search_word_verti(const std::string& word, const std::vector<std::string>& grid, int& found_row, int& found_col){
	int cols = grid[0].size();
	int rows = grid.size(); 
	int word_pos = 0;
	bool matches = true;
	bool found = false;
	//vertical search next
	for(int col = 0; col < cols && found == false; col++){
		for(int row = 0; row + word.size() <= rows && found == false; row++){
			word_pos = 0;
			matches = true;
			while(word_pos < word.size() && matches == true){
				if(grid[row + word_pos][col] != word[word_pos]){
					matches = false;
				}
			word_pos++;
			}
			if(matches == true){
				found = true;
				found_row = row;
				found_col = col;
			}
		}
	}
	return found;
}

void mark_word(std::vector<std::string>& solution, const std::string& word, int start_row, int start_col, bool horizontal){
	for(int i = 0; i < word.size(); i++){
		if(horizontal == true){
			solution[start_row][start_col + i] = word[i];
		}
		else {
			solution[start_row + i][start_col] = word[i];
		}
	}
}

void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
	int cols = grid[0].size();
	int rows = grid.size();
	int found_row;
	int found_col;
	for(int i = 0; i < rows; i++){
		solution.push_back(std::string());
		for(int j = 0; j < cols; j++){
			solution[i].push_back('#');
		}
	}
	for(int i = 0; i < words.size(); i++){
		if(search_word_hori(words[i], grid, found_row, found_col) == true){
			mark_word(solution, words[i], found_row, found_col, true);
		}
		else if (search_word_verti(words[i], grid, found_row, found_col) == true){
			mark_word(solution, words[i], found_row, found_col, false);
		}
		else {
			not_found.push_back(words[i]);
		}
	}
}
		
			



int main(){
	// Test 1: spec example
	std::vector<std::string> grid1 = {"xappleg","dzeazkg","zwazzbx","dxnqzoy","qyueytp","pythtyg"};
	std::vector<std::string> words1 = {"peanut","bot","mango","apple","cinnamon"};
	std::vector<std::string> expected_solution1 = {"#apple#","##e####","##a##b#","##n##o#","##u##t#","##t####"};
	std::vector<std::string> expected_not_found1 = {"mango","cinnamon"};
	std::vector<std::string> solution1;
	std::vector<std::string> not_found1;
	find_words(grid1, words1, solution1, not_found1);
	if(solution1 == expected_solution1 && not_found1 == expected_not_found1){
		std::cout << "test 1 passed" << std::endl;
	}
	else {
		std::cout << "test 1 failed" << std::endl;
	}

	// Test 2: two words in the same row
	std::vector<std::string> grid2 = {"zapplexyzwxbotyz"};
	std::vector<std::string> words2 = {"bot","apple"};
	std::vector<std::string> expected_solution2 = {"#apple#####bot##"};
	std::vector<std::string> expected_not_found2 = {};
	std::vector<std::string> solution2;
	std::vector<std::string> not_found2;
	find_words(grid2, words2, solution2, not_found2);
	if(solution2 == expected_solution2 && not_found2 == expected_not_found2){
		std::cout << "test 2 passed" << std::endl;
	}
	else {
		std::cout << "test 2 failed" << std::endl;
	}
	for(int i = 0; i < solution2.size(); i++){
		std::cout << solution2[i] << std::endl;
	}
	return 0;
}