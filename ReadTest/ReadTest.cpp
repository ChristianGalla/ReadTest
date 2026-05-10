#include "ReadTest.h"

using namespace std;

int main()
{
	ReadTest program;
    program.runMainLoop();
    return 0;
}

ReadTest::ReadTest()
{
}

void ReadTest::init()
{
    cout << "Read test" << endl;
    do {
        cout << "Enter file path: ";
        getline(cin, filePath);
    } while (filePath.empty());
}

void ReadTest::showProgramSelection() const
{
    cout << "Select program:" << endl;
    cout << " s: Show current file path" << endl;
    cout << " e: Enter new file path" << endl;
    // cout << " i: Show file info" << endl;
    cout << " p: Read the file using POSIX _read" << endl;
    cout << " b: Read the file using fread" << endl;
    cout << " f: Read the file using fstream" << endl;
    cout << " q: Quit" << endl;
}

void ReadTest::runMainLoop()
{
    init();
    char selection;

    while (true)
    {
        showProgramSelection();
        cin >> selection;
        switch (selection)
        {
        case 's':
            showCurrentFilePath();
            break;
        case 'e':
            enterNewFilePath();
            break;
        case 'i':
            showFileInfo();
            break;
        case 'p':
            readFilePosix();
            break;
        case 'b':
            readFileBuffered();
            break;
        case 'f':
            readFileStream();
            break;
        case 'q':
            endProgram();
            return;
        default:
            handleUnknownSelection();
            break;
        }
        cout << endl;
    }
}
void ReadTest::readFileStream() const {
    ifstream file;
    file.open(filePath, fstream::in);    
    if (file.fail()) {
        cout << "Failed to open file" << endl;
        return;
    }
    cout << "Open succeeded" << endl;

    auto startPos = file.tellg();
    file.seekg(0, ios::end);
    if (file.fail()) {
        cout << "Failed to go to the end of the file" << endl;
        return;
    }
    auto endPos = file.tellg();
    const auto fsize = (endPos - startPos);
    cout << "File size: " << fsize << endl;

    file.seekg(0, ios::beg);
    if (file.fail()) {
        cout << "Failed to go to the beginning of the file" << endl;
        return;
    }

    string buffer;
    file >> buffer;
    if (file.fail()) {
        cout << "Failed to read file" << endl;
        return;
    }

    cout << "Read: " << buffer << endl;

    file.close();
}

void ReadTest::readFileBuffered() const
{
    FILE *fileHandle;

    // intentionally using deprecated fopen to test behavior in old programs
    // in new programs _sopen_s should be used instead
#pragma warning(suppress: 4996)
    fileHandle = fopen(filePath.c_str(), "rt"); // C4996
    if (fileHandle == nullptr) {
        cout << "Open failed";
        return;
    }
    
    cout << "Open succeeded" << endl;

    int fseekReturn = fseek(fileHandle, 0, SEEK_END);
    if (fseekReturn != 0) {
        cout << "Failed to seek to the end of the file" << endl;
        fclose(fileHandle);
		return;
    }
	int fileSize = ftell(fileHandle);
    if (fileSize == -1) {
        cout << "Failed to get the file size" << endl;
		fclose(fileHandle);
    }
    cout << "File size: " << fileSize << endl;

    rewind(fileHandle);
    char* buffer = (char*)calloc(fileSize + 1, sizeof(char));

    if (buffer == nullptr) {
        fclose(fileHandle);
        cout << "Failed to allocate memory buffer" << endl;
        return;
    }

#pragma warning(suppress: 6386)
    int itemsRead = fread(buffer, sizeof(char), fileSize, fileHandle);
    cout << "Read " << itemsRead << " characters from the file" << endl;
    int readResult = ferror(fileHandle);
    if (readResult != 0) {
        int isEof = feof(fileHandle);
        if (isEof) {
            cout << "Read the full file" << endl;
        } else {
            cout << "Failed to read the file" << endl;
        }
    }
    else {
        cout << "Read: " << buffer << endl;
    }

    free(buffer);

    fclose(fileHandle);
}

void ReadTest::readFilePosix() const
{
    int fileHandle;

	// intentionally using deprecated _open to test behavior in old programs
    // in new programs _sopen_s should be used instead
#pragma warning(suppress: 4996)
    fileHandle = _open(filePath.c_str(), _O_RDONLY); // C4996
    if (fileHandle == -1) {
        cout << "Open failed";
        return;
    }

    cout << "Open succeeded" << endl;

#pragma warning(suppress: 4996)
    int length = _lseek(fileHandle, 0, SEEK_END);
    cout << "File size: " << length << endl;

    _lseek(fileHandle, 0, SEEK_SET);
    char* buffer = (char*)calloc(sizeof(char), length + 1);

    if (buffer == nullptr) {
        _close(fileHandle);
        cout << "Failed to allocate memory buffer" << endl;
        return;
    }

    int readResult = _read(fileHandle, buffer, length);
    if (readResult == -1) {
        cout << "Failed to read the file" << endl;
    }
    else {
        cout << "Read: " << buffer << endl;
    }

    free(buffer);

    _close(fileHandle);
}

void ReadTest::handleUnknownSelection() const
{
    cout << "Unknown selection" << endl << endl;
}

void ReadTest::endProgram() const
{
    cout << "Quitting..." << endl;
}

void ReadTest::showFileInfo() const
{
    cout << "File info for: " << filePath << endl;
    // Here you would add code to display actual file information
    cout << "(File info functionality not implemented)" << endl << endl;
}

void ReadTest::enterNewFilePath()
{
    do {
        cin.ignore(); // Clear the newline character from the input buffer
        cout << "Enter new file path: ";
        getline(cin, filePath);
    } while (filePath.empty());
    cout << endl;
}

void ReadTest::showCurrentFilePath() const
{
    cout << "Current file path: " << filePath << endl << endl;
}
