import sys;
import StreamReader;
import FileManager;
from time import sleep;
def CheckArguments():
    if len(sys.argv)>1:
        if(sys.argv[1] == "-h"):
            print("usage: python3 grab.py <serial_port> <monitor_speed> <filename>")
    else:
        print("incorrect number of arguments, type: grab -h")
    exit()


def main():
    if(len(sys.argv)<4):
        CheckArguments()
    else:
        stream = StreamReader.StreamReader(sys.argv[1], sys.argv[2])
        manager = FileManager.FileManager(sys.argv[3])
        stream.Open()
        manager.OpenFile()
        while True:
            reading = stream.Read()
            manager.WriteToFile(reading)
        
main()