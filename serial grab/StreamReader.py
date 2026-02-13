import serial;
from serial import SerialException
class StreamReader:
    def __init__(self, serialPort, baud):
        self._serialPort = serialPort
        self._baud = baud
    def Open(self):
        try:
            self._ser = serial.Serial(self._serialPort, self._baud, timeout=1) 
        except SerialException:
            print("Unable to open port")
            exit()
        with self._ser:
            print("connection established")
    def Read(self):
        if(self._ser.is_open == False):
            self._ser.open()
        try:
            reading = self._ser.readline()
        except SerialException:
            print("unable to read serial")
            return -1
        return reading.decode("utf-8")
    
    #prova commit...