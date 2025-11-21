//
// Created by Mark LeBlanc on 10/17/21.
// updated 09/07/2025 (mdl)
//

#ifndef SOLUTION_TEXTMINER_H
#define SOLUTION_TEXTMINER_H

using namespace std;


const long MAX_WORDS = 10000; //
const char DELIMITER = ' ';   // words assumed separated by whitespace (space, tab, newline)

class TextMiner {
  public:
    TextMiner(string& filename);

    long   readFileIntoOneString();
    void   splitTextIntoWords();
    string findLongestWord();
    long   findNumberOfPalindromes();
    bool   isPalindrome(string& aWord) const;

    // getters
    string getFilename() const;
    string getAllText() const;
    long   getNumberOfLines() const;
    long   getNumberOfWords() const;
    void getLongestWord(string word) ;
    void getNumberOfPalindromes(long Palin);
  void setNumberOfAWords(long a);
  long getNumberOfWordsWithDoubleLetters() const;
  long numberOfWordsContainingTheLetter(char letter) const;
  void setNumberOfWordsWithDoubleLettersOrSpecificLetter (long doublett, long numlett);
  void setLetter(char letter);

    void   printStats() const;

  //Pre: (allWords[] from text file containing happy words), (allWords from text file
  // containing sad words), and (allWords from current text file) (assigned startingVal)
  //Post: startingVal = startingVal - 1 if word is sad
  // startingVal = startingVal + 1 if word is happy
  //Return: (negative value if sad) (positive value if happy)
  double getsentimentanalysis(double startingVal, TextMiner happy, TextMiner sad, TextMiner Nega);

  string getLowerWord(string Word);

  private:
    bool   filenameKnown;       // true if we know the name of the filename
    bool   fileIsLoaded;        // true if we've read the lines in the file

    string filename;            // actual text filename opened, e.g., "mobyDick.txt"

    string allText;             // the entire text file stored as one string
    long   numberOfLines;       // number of lines in the original file

    string allWords[MAX_WORDS]; // allText (the entire file) stored as an array of words
    long   numberOfWords;       // 0 <= total number of words in the file <= MAX_WORDS

    long   numberOfPalindromes; // number of palindromes found in the file
    string longestWord;         // the word with the most letters in the entire text

    long doubleletteredWords;
    long AmountofWordswithLetter;
    char Letter;
}; // end class TextMiner


#endif //SOLUTION_TEXTMINER_H
