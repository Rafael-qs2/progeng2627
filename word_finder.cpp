#include <iostream>
#include <vector>
#include <string>

bool check_row(int row, int col, const std::vector<std::string>& grid, std::string word){

    int word_len = word.size();
    int row_len = grid[row].size();

    if(col + word_len > row_len){
        return false;
    }

    for(int i = 0; i < word_len; i++){
        if(grid[row][col + i] != word[i]){
            return false;
        }
    }

    return true;
}

bool check_column(int row, int col, const std::vector<std::string>& grid, std::string word){
    
    int word_len = word.size();
    int nb_rows = grid.size();

    if(row + word_len > nb_rows){
        return false;
    }

    for(int i = 0; i < word_len; i++){
        if(grid[row + i][col] != word[i]){
            return false;
        }
    }

    return true;
}

// looks for the word in the grid, and puts its letters in solution & returns true if found
bool mark_word(const std::vector<std::string>& grid, std::vector<std::string>& solution, std::string word){

    int word_len = word.size();
    int nb_rows = grid.size();

    if(word_len == 0){
        return false;
    }

    for(int row = 0; row < nb_rows; row++){

        int row_len = grid[row].size();

        for(int col = 0; col < row_len; col++){

            if(check_row(row, col, grid, word)){
                for(int i = 0; i < word_len; i++){
                    solution[row][col + i] = word[i];
                }
                return true;
            }

            if(check_column(row, col, grid, word)){
                for(int i = 0; i < word_len; i++){
                    solution[row + i][col] = word[i];
                }

                return true;
            }
        }
    }

    return false;
}

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)  {
    solution.clear();
    not_found.clear();

    int nb_rows = grid.size();
    int nb_words = words.size();

    for(int row = 0; row < nb_rows; row++){
        std::string blank_row = "";

        for(int col = 0; col < grid[row].size(); col++){
            blank_row += '#';
        }

        solution.push_back(blank_row);
    }

    for(int i = 0; i < nb_words; i++){
        if(!mark_word(grid, solution, words[i])){
            not_found.push_back(words[i]);
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "gbsfilamenth",
        "dugutiujmqaa",
        "xlaqigajoplw",
        "pbkclhalogen",
        "afsgwtjbdldl",
        "plkjmuisbjik",
        "scircuitcosf",
        "ertyuiokjnog",
        "incandescent"
    };

    std::vector<std::string> words = {"filament", "bulb", "tungsten", "light", "emission", "circuit", "incandescent", "edison", "halogen", "power"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#b#filament#",
        "#u###i######",
        "#l###g######",
        "#b###halogen",
        "#####t####d#",
        "##########i#",
        "#circuit##s#",
        "##########o#",
        "incandescent"
    };

    std::vector<std::string> expected_not_found = {"tungsten", "emission", "power"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << std::endl;

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}