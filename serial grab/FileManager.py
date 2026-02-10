class FileManager:
    counter = 0
    def __init__(self, fileName):
        self._fileName = fileName
    def OpenFile(self):
        try:
            self._file = open(self._fileName, 'a')
        except OSError:
            print("unable to open file")
            exit()
        print("file ready")
    def WriteToFile(self, reading):
        if(reading == -1):
            self.CloseFile()
        else:
            try:
                self._file.write(reading)
            except OSError:
                print("unable to write on file")
            print(str(FileManager.counter) + ':' +reading)
            FileManager.counter+=1
            
    def CloseFile(self):
        try:
            self._file.close()
            print("closing file")
        except OSError:
            print("unable to close file")
        exit()