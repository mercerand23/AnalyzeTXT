//
// Created by Mark LeBlanc on 10/17/21.
// updated 09/07/2025 (mdl)
//
#include <iostream>
#include <fstream>
#include <sstream>

#include <assert.h>


#include "TextMiner.h"


// ugh, need documentation for this CTOR
// should we have a default CTOR?

TextMiner::TextMiner(string& newFilename) {
    filename      = newFilename;
    filenameKnown = true;
    fileIsLoaded  = false;

    longestWord         = "";
    allText             = "";
    numberOfLines       = 0;
    numberOfPalindromes = 0;
    numberOfWords       = 0;

}


// ------- OBJECTs can do these ACTIONS/BEHAVIORS ----------------------------
// -----------------------------------------------------------------------------------------
long TextMiner::readFileIntoOneString() {
    // SUMMARY: open and read lines from a file of text; save in one big string, allText
    // PRE: filenameKnown is true (we know the filename to open)
    // POST: private member allText stores the entire file as one string,
    //       private member numberOfLines set to number of successfully read input lines,
    //       private member fileIsLoaded set to true on success, false otherwise,
    //       and RETURNS the number of lines in the original file
    assert(filenameKnown == true);

    numberOfLines = 0;

    ifstream FIN;
    FIN.open( filename.c_str() );

    if ( FIN.is_open() ) {
        string theText;
        string line;

        getline(FIN, line);  // does getline remove the newline?
        theText = line;
        while (FIN) // while we are NOT at the End Of the File (EOF)
        {

            if (numberOfLines == 0)
                theText = line;
            else {
                //cout << line << endl;
                theText = theText + DELIMITER + line;
            }
            numberOfLines++;

            // get the next line, if any more
            getline(FIN, line);
        }
        FIN.close();

        // save the entire text into the object
        allText = theText;
    }
    else {
        cout << "File" << filename << " did NOT open." << endl;
        fileIsLoaded = false;
    }

    if (numberOfLines > 0)
        fileIsLoaded = true;

    return numberOfLines;
} // end method: TextMiner::readFileIntoOneString()


void TextMiner::splitTextIntoWords() {
    // PRE: fileIsLoaded is true (we have read the file lines into one string already)
    // POST: private member array allWords[] holds each individual word
    assert(fileIsLoaded == true);

    string nextWord;

    long i=0;

    // what is this doing?
    istringstream wordsAsStream(allText);
    while (getline(wordsAsStream, nextWord, DELIMITER)) {
        cout << nextWord << endl;
        allWords[i] = nextWord;
        i++;
    } // while more words to split up
    numberOfWords = i;

}

void TextMiner::printStats() const {
    if (fileIsLoaded) {
        cout << endl;
        cout << "---- File STATS -----------------------------------------------" << endl;
        cout << "Filename:              " << filename << endl;
        cout << "Number of lines:       " << numberOfLines << endl;
        cout << "Number of words:       " << numberOfWords << endl;
        cout << "Longest word:          " << longestWord << " (" << longestWord.length() << " letters)" << endl;
        cout << "Number of palindromes: " << numberOfPalindromes << endl;
        cout << "Number of words with double letters: " << doubleletteredWords << endl;
        cout << "Number of words with letter " << Letter << ": " << AmountofWordswithLetter << endl;
        cout << "---------------------------------------------------------------" << endl;
    } else {
        cout << "No Stats yet; file: " << filename << " has not been loaded. (call readFileIntoOneString() )." << endl;
    }

} // end printStats()


// ------- GETTERS ----------------------------
string TextMiner::getFilename() const {
    return filename;
}

long TextMiner::getNumberOfWords() const {
    return numberOfWords;
}


//Pre: Nothing (no arguments in this function)
//Post:
//  instantiates variables string longword,
//  assigns shorts leng, maxLength, and Index = 0.
//  Loops through allWords list,
//      if the next word seen is longer than the previous longest word,
//      locates the index, determines the word at that index, returns it
//return: string longword
string TextMiner::findLongestWord() {
    string longword;
    short leng = 0;
    short maxLength = 0;
    short Index = 0;
    for (short i = 0; i < numberOfWords; i++) {

        leng = allWords[i].length();

        if (leng > maxLength) {
            maxLength = leng;
            Index = i;
        }
    }
    longword = allWords[Index];
    getLongestWord(longword);
    return longword;
    }

//Pre: (assigned word)
//Post: longestWord = word
void TextMiner::getLongestWord(string word) {
    longestWord = word;

}
//Pre:
//Post:
//return:
long   TextMiner::findNumberOfPalindromes() {
    long numberOfPalindromes = 0;
    for (short i = 0; i < numberOfWords; i++) {
        if (isPalindrome(allWords[i])) {
            numberOfPalindromes++;
        }
    }
    getNumberOfPalindromes(numberOfPalindromes);
    return numberOfPalindromes;
}
//Pre: (assigned string)
//Post: if String aWord is determined to be a palindrome it will return true
// otherwise it will return false.
//Return: bool
bool TextMiner::isPalindrome(string& aWord) const {
    bool isWordPalindrome = true;
    for (short i = 0; i < aWord.length(); i++) {
        if (aWord[i] != aWord[aWord.length() - i - 1]) {
            isWordPalindrome = false;
        }
    }
    return isWordPalindrome;
}
//Pre: (assigned Palin)
//Post: changes numberOfPalindromes in the class to assigned long
void TextMiner::getNumberOfPalindromes(long Palin) {
    numberOfPalindromes = Palin;
}

//Pre: allWords contains complete list of strings
//Post: each string in allWords with a length > 1 are checked if they have 2 of the same
// letters next to each other (NOT case-sensitive) and if so it adds one to the
// NumberOfWordsWithDoubleLetters counter
//Return: long NumberOfWordsWithDoubleLetters
long TextMiner::getNumberOfWordsWithDoubleLetters() const {
    long NumberOfWordsWithDoubleLetters = 0;
    bool founddoubleletter = false;
    string word;
    for (short i = 0; i < numberOfWords; i++) {
        word = allWords[i];
        if (word.length() > 1) {
            for (short j = 1; j < word.length(); j++) {
                if (tolower(word[j]) == tolower(word[j - 1])) {
                founddoubleletter = true;
                }
            }
        }
        if (founddoubleletter) {
            NumberOfWordsWithDoubleLetters++;
            founddoubleletter = false;
        }
    }

    return NumberOfWordsWithDoubleLetters;
}

//Pre: (assigned letter) (Assumed Lower)
//Post: Each string in allWords is checked if they have a specific letter
// if so NumberOfWordsContainingTheLetter counter is incremented by 1
//Return: long NumberOfWordsContainingTheLetter
long TextMiner::numberOfWordsContainingTheLetter(char letter) const {
    long NumberOfWordsContainingTheLetter = 0;
    bool foundletter = false;
    string word;
    for (short i = 0; i < numberOfWords; i++) {
        word = allWords[i];
        for (short j = 0; j < word.length(); j++) {
            if (letter == tolower(word[j])) {
                foundletter = true;
            }
        }
        if (foundletter) {
            NumberOfWordsContainingTheLetter++;
            foundletter = false;
        }
    }
    return NumberOfWordsContainingTheLetter;
}

//Pre: (assigned doublett) (assigned numlett)
//Post: doubleletteredWords == doublett
//      AmountofWordswithLetter == numlett
void TextMiner::setNumberOfWordsWithDoubleLettersOrSpecificLetter
(long doublett, long numlett) {
    doubleletteredWords = doublett;
    AmountofWordswithLetter = numlett;
}

//Pre: (assigned letter)
//Post: Letter == letter (setter function)
void TextMiner::setLetter(char letter) {
    Letter = letter;
}

double TextMiner::getsentimentanalysis(double startingVal, TextMiner happy, TextMiner sad, TextMiner Nega) {

    string Word;
    string test;
    string test2;
    string happyWord;
    string sadWord;
    string no;
    double sentimentanalysis = startingVal;
    for (long i = 0; i < numberOfWords; i++) {
        Word = allWords[i];
        Word = getLowerWord(Word);
        if (i == 0) {
            for (long j = 0; j < happy.numberOfWords; j++) {
                happyWord = happy.allWords[j];
                happyWord = getLowerWord(happyWord);
                if (Word == happyWord) {
                    sentimentanalysis = sentimentanalysis + 1;
                }
            }
            for (long k = 0; k < sad.numberOfWords; k++) {
                sadWord = sad.allWords[k];
                sadWord = getLowerWord(sadWord);
                if (Word == sadWord) {
                    sentimentanalysis = sentimentanalysis - 1;
                }
            }
        }
        if (i == 1)
            {
            for (long j = 0; j < happy.numberOfWords; j++) {
                happyWord = happy.allWords[j];
                happyWord = getLowerWord(happyWord);
                if (Word == happyWord) {
                    sentimentanalysis = sentimentanalysis + 1;
                    test = allWords[i-1];
                    test = getLowerWord(test);
                    for (long l = 0 ; l < Nega.numberOfWords; l++) {
                        no = Nega.allWords[l];
                        no = getLowerWord(no);
                        if (test == no) {
                            sentimentanalysis = sentimentanalysis - 2;
                        }
                    }
                }

            }
            for (long k = 0; k < sad.numberOfWords; k++) {
                sadWord = sad.allWords[k];
                sadWord = getLowerWord(sadWord);
                if (Word == sadWord) {
                    sentimentanalysis = sentimentanalysis - 1;
                    test = allWords[i-1];
                    test = getLowerWord(test);
                    for (long l = 0 ; l < Nega.numberOfWords; l++) {
                        no = Nega.allWords[l];
                        no = getLowerWord(no);
                        if (test == no) {
                            sentimentanalysis = sentimentanalysis + 2;
                        }
                    }
                }
            }
        }
        if (i >= 2) {
            for (long j = 0; j < happy.numberOfWords; j++) {
                happyWord = happy.allWords[j];
                happyWord = getLowerWord(happyWord);
                if (Word == happyWord) {
                    sentimentanalysis = sentimentanalysis + 1;
                    test = allWords[i-1];
                    test2 = allWords[i-2];
                    test = getLowerWord(test);
                    test2 = getLowerWord(test2);
                    for (long l = 0 ; l < Nega.numberOfWords; l++) {
                        no = Nega.allWords[l];
                        no = getLowerWord(no);
                        if (test == no or test2 == no) {
                            sentimentanalysis = sentimentanalysis - 2;
                        }
                    }
                }
            }
            for (long k = 0; k < sad.numberOfWords; k++) {
                sadWord = sad.allWords[k];
                sadWord = getLowerWord(sadWord);
                if (Word == sadWord) {
                    sentimentanalysis = sentimentanalysis - 1;
                    test = allWords[i-1];
                    test2 = allWords[i-2];
                    test = getLowerWord(test);
                    test2 = getLowerWord(test2);
                    for (long l = 0 ; l < Nega.numberOfWords; l++) {
                        no = Nega.allWords[l];
                        no = getLowerWord(no);
                        if (test == no or test2 == no) {
                            sentimentanalysis = sentimentanalysis + 2;
                        }
                    }
                }
            }
        }
    }
    return sentimentanalysis;
}

string TextMiner::getLowerWord(string Word) //returns lowercase word
{

    string letter;
    string lowerWord = "                                                                                              ";
    for (long i = 0; i < Word.length(); i++) {
        char c;
        c = tolower(static_cast<unsigned char>(Word[i]));
        letter = c;
        lowerWord.append(letter);
    }
    return lowerWord;
}