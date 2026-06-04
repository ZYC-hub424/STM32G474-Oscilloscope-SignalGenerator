"""主窗口 - 示波器与信号发生器控制界面"""
from PyQt5.QtWidgets import (QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
                             QSplitter, QPushButton, QComboBox, QLabel,
                             QLineEdit, QGroupBox, QFormLayout, QStatusBar,
                             QSpinBox, QDoubleSpinBox)
from PyQt5.QtCore import Qt, QTimer
from PyQt5.QtGui import QFont
from ui.scope_widget import ScopeWidget
from ui.signal_widget import SignalWidget
from communication.serial_manager import SerialManager


class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.serial_mgr = SerialManager()
        self.init_ui()
        self.init_timers()

    def init_ui(self):
        self.setWindowTitle("STM32G474 示波器与信号发生器")
        self.setMinimumSize(1200, 700)

        # 中央控件
        central = QWidget()
        self.setCentralWidget(central)
        main_layout = QVBoxLayout(central)

        # 工具栏：串口设置
        toolbar = QHBoxLayout()
        toolbar.addWidget(QLabel("串口:"))
        self.port_combo = QComboBox()
        self.port_combo.setMinimumWidth(120)
        toolbar.addWidget(self.port_combo)
        
        toolbar.addWidget(QLabel("波特率:"))
        self.baud_combo = QComboBox()
        self.baud_combo.addItems(["9600", "19200", "38400", "57600", "115200", "230400", "460800", "921600"])
        self.baud_combo.setCurrentText("115200")
        toolbar.addWidget(self.baud_combo)
        
        self.connect_btn = QPushButton("连接")
        self.connect_btn.clicked.connect(self.toggle_connection)
        toolbar.addWidget(self.connect_btn)
        
        self.refresh_btn = QPushButton("刷新")
        self.refresh_btn.clicked.connect(self.refresh_ports)
        toolbar.addWidget(self.refresh_btn)
        
        toolbar.addStretch()
        main_layout.addLayout(toolbar)

        # 主分割区域
        splitter = QSplitter(Qt.Horizontal)
        
        # 左侧：信号发生器控制
        self.signal_widget = SignalWidget()
        self.signal_widget.send_command.connect(self.send_command)
        splitter.addWidget(self.signal_widget)
        
        # 右侧：示波器显示
        self.scope_widget = ScopeWidget()
        splitter.addWidget(self.scope_widget)
        
        splitter.setSizes([300, 900])
        main_layout.addWidget(splitter)

        # 状态栏
        self.statusBar().showMessage("未连接")

    def init_timers(self):
        # 定时刷新串口列表
        self.port_timer = QTimer()
        self.port_timer.timeout.connect(self.refresh_ports)
        self.port_timer.start(2000)
        self.refresh_ports()
        
        # 定时读取串口数据
        self.read_timer = QTimer()
        self.read_timer.timeout.connect(self.read_serial_data)
        self.read_timer.start(50)

    def refresh_ports(self):
        current = self.port_combo.currentText()
        self.port_combo.clear()
        ports = self.serial_mgr.list_ports()
        self.port_combo.addItems(ports)
        if current in ports:
            self.port_combo.setCurrentText(current)

    def toggle_connection(self):
        if self.serial_mgr.is_connected():
            self.serial_mgr.disconnect()
            self.connect_btn.setText("连接")
            self.statusBar().showMessage("已断开")
        else:
            port = self.port_combo.currentText()
            baud = int(self.baud_combo.currentText())
            if self.serial_mgr.connect(port, baud):
                self.connect_btn.setText("断开")
                self.statusBar().showMessage(f"已连接 {port} @ {baud} bps")
            else:
                self.statusBar().showMessage(f"连接失败: {port}")

    def send_command(self, data: bytes):
        self.serial_mgr.send(data)

    def read_serial_data(self):
        if not self.serial_mgr.is_connected():
            return
        data = self.serial_mgr.read()
        if data:
            self.scope_widget.process_data(data)