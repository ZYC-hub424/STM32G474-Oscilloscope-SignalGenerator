"""串口通信管理"""
import serial
import serial.tools.list_ports


class SerialManager:
    def __init__(self):
        self.ser = None
        self._connected = False

    def list_ports(self):
        """列出可用串口"""
        ports = serial.tools.list_ports.comports()
        return [p.device for p in ports]

    def connect(self, port: str, baudrate: int = 115200, timeout: float = 0.1):
        """连接串口"""
        try:
            if self.ser and self.ser.is_open:
                self.ser.close()
            self.ser = serial.Serial(port, baudrate, timeout=timeout)
            self._connected = True
            return True
        except Exception as e:
            print(f"串口连接失败: {e}")
            self._connected = False
            return False

    def disconnect(self):
        """断开串口"""
        if self.ser and self.ser.is_open:
            self.ser.close()
        self._connected = False

    def is_connected(self) -> bool:
        return self._connected

    def send(self, data: bytes):
        """发送数据"""
        if self._connected and self.ser and self.ser.is_open:
            try:
                self.ser.write(data)
            except Exception as e:
                print(f"发送失败: {e}")
                self._connected = False

    def read(self) -> bytes:
        """读取数据"""
        if self._connected and self.ser and self.ser.is_open:
            try:
                if self.ser.in_waiting > 0:
                    return self.ser.read(self.ser.in_waiting)
            except Exception as e:
                print(f"读取失败: {e}")
                self._connected = False
        return b''