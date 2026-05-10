#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <io.h>
#include <stdio.h>

class ReadTest
{
private:
	std::string filePath;

	void init();
	void handleUnknownSelection() const;
	void endProgram() const;
	void showFileInfo() const;
	void enterNewFilePath();
	void showCurrentFilePath() const;
	void showProgramSelection() const;
	void readFilePosix() const;
	void readFileBuffered() const;
	void readFileStream() const;

public:
	ReadTest();
	void runMainLoop();
};

