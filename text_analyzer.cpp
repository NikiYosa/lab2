#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <sstream>

using namespace std;

int countWords(const string& sentence) 
{
    stringstream ss(sentence);
    string word;
    int count = 0;
    
    while (ss >> word) 
    {
        while (!word.empty() && ispunct(word.front())) 
        {
            word.erase(0, 1);
        }
        while (!word.empty() && ispunct(word.back())) 
        {
            word.pop_back();
        }
        
        if (!word.empty()) 
        {
            count++;
        }
    }
    
    return count;
}

vector<string> splitIntoSentences(const string& text) 
{
    vector<string> sentences;
    string currentSentence;
    
    for (char c : text) 
    {
        currentSentence += c;
        
        if (c == '.' || c == '!' || c == '?') 
        {
            size_t start = currentSentence.find_first_not_of(" \t\n");
            if (start != string::npos) 
            {
                sentences.push_back(currentSentence.substr(start));
            } else 
            {
                sentences.push_back(currentSentence);
            }
            currentSentence.clear();
        }
    }
    
    if (!currentSentence.empty()) 
    {
        size_t start = currentSentence.find_first_not_of(" \t\n");
        if (start != string::npos) 
        {
            sentences.push_back(currentSentence.substr(start));
        }
    }
    
    return sentences;
}

int main() 
{
    string filename;
    int requiredWords;
    
    cout << "Enter filename: ";
    getline(cin, filename);
    
    cout << "Enter number of words: ";
    cin >> requiredWords;
    cin.ignore();
    
    ifstream inputFile(filename);
    
    if (!inputFile.is_open()) 
    {
        cout << "Error opening file: " << filename << endl;
        return 1;
    }
    
    string text;
    string line;
    
    while (getline(inputFile, line)) 
    {
        text += line + " ";
    }
    
    inputFile.close();
    
    vector<string> sentences = splitIntoSentences(text);
    
    cout << "\nSentences with " << requiredWords << " words:\n";
    cout << "========================================\n";
    
    bool found = false;
    for (const auto& sentence : sentences) 
    {
        int wordCount = countWords(sentence);
        
        if (wordCount == requiredWords) 
        {
            cout << sentence << endl;
            cout << "(words: " << wordCount << ")\n";
            cout << "----------------------------------------\n";
            found = true;
        }
    }
    
    if (!found) 
    {
        cout << "No sentences with " << requiredWords << " words found.\n";
    }
    
    cout << "\nStatistics:\n";
    cout << "Total sentences: " << sentences.size() << endl;
    
    for (int i = 1; i <= 10; i++) 
    {
        int count = 0;
        for (const auto& sentence : sentences) 
        {
            if (countWords(sentence) == i) 
            {
                count++;
            }
        }
        if (count > 0) 
        {
            cout << "Sentences with " << i << " words: " << count << endl;
        }
    }
    
    return 0;
}