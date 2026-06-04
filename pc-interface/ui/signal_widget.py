"""信号发生器控制面板"""
from PyQt5.QtWidgets import (QWidget, QVBoxLayout, QGroupBox, QRadioButton,
                             QPushButton, QLabel, QDoubleSpinBox, QSpinBox,
                             QFormLayout, QHBoxLayout, QButtonGroup)
from PyQt5.QtCore import Qt, pyqtSignal
from communication.protocol import ProtocolHandler


class SignalWidget(QWidget):
    send_command = pyqtSignal(bytes)
    
    def __init__(self, parent=None):
        super().__init__(parent)
        self.protocol = ProtocolHandler()
        self.init_ui()
        self.setMinimumWidth(280)

    def init_ui(self):
        layout = QVBoxLayout(self)
        
        # 标题
        title = QLabel("信号发生器")
        title.setStyleSheet("font-size: 16px; font-weight: bold; padding: 5px;")
        title.setAlignment(Qt.AlignCenter)
        layout.addWidget(title)
        
        # 波形选择
        wave_group = QGroupBox("波形选择")
        wave_layout = QVBoxLayout(wave_group)
        
        self.wave_group = QButtonGroup()
        self.wave_sine = QRadioButton("正弦波")
        self.wave_tri = QRadioButton("三角波")
        self.wave_square = QRadioButton("方波")
        self.wave_dc = QRadioButton("直流 DC")
        
        self.wave_group.addButton(self.wave_sine, 1)
        self.wave_group.addButton(self.wave_tri, 2)
        self.wave_group.addButton(self.wave_square, 3)
        self.wave_group.addButton(self.wave_dc, 4)
        
        self.wave_sine.setChecked(True)
        
        wave_layout.addWidget(self.wave_sine)
        wave_layout.addWidget(self.wave_tri)
        wave_layout.addWidget(self.wave_square)
        wave_layout.addWidget(self.wave_dc)
        layout.addWidget(wave_group)
        
        # 参数设置
        param_group = QGroupBox("参数设置")
        param_layout = QFormLayout(param_group)
        
        self.freq_spin = QDoubleSpinBox()
        self.freq_spin.setRange(1, 100000)
        self.freq_spin.setValue(1000)
        self.freq_spin.setSuffix(" Hz")
        param_layout.addRow("频率:", self.freq_spin)
        
        self.amp_spin = QDoubleSpinBox()
        self.amp_spin.setRange(0.1, 3.3)
        self.amp_spin.setValue(1.0)
        self.amp_spin.setSingleStep(0.1)
        self.amp_spin.setSuffix(" V")
        param_layout.addRow("幅度:", self.amp_spin)
        
        self.offset_spin = QDoubleSpinBox()
        self.offset_spin.setRange(0, 3.3)
        self.offset_spin.setValue(1.65)
        self.offset_spin.setSingleStep(0.1)
        self.offset_spin.setSuffix(" V")
        param_layout.addRow("偏置:", self.offset_spin)
        
        layout.addWidget(param_group)
        
        # 控制按钮
        btn_layout = QHBoxLayout()
        self.start_btn = QPushButton("启动")
        self.start_btn.setStyleSheet("background-color: #4CAF50; color: white; padding: 8px;")
        self.start_btn.clicked.connect(self.on_start)
        btn_layout.addWidget(self.start_btn)
        
        self.stop_btn = QPushButton("停止")
        self.stop_btn.setStyleSheet("background-color: #f44336; color: white; padding: 8px;")
        self.stop_btn.clicked.connect(self.on_stop)
        btn_layout.addWidget(self.stop_btn)
        layout.addLayout(btn_layout)
        
        # 状态指示
        self.status_label = QLabel("状态: 停止")
        self.status_label.setAlignment(Qt.AlignCenter)
        layout.addWidget(self.status_label)
        
        layout.addStretch()

    def on_start(self):
        wave_type = self.wave_group.checkedId()
        freq = int(self.freq_spin.value())
        amp_val = int(self.amp_spin.value() / 3.3 * 4095)
        offset_val = int(self.offset_spin.value() / 3.3 * 4095)
        
        # 发送命令
        self.send_command.emit(self.protocol.cmd_set_wave_type(wave_type))
        self.send_command.emit(self.protocol.cmd_set_freq(freq))
        self.send_command.emit(self.protocol.cmd_set_amplitude(amp_val))
        self.send_command.emit(self.protocol.cmd_set_dc_offset(offset_val))
        self.send_command.emit(self.protocol.cmd_sig_start())
        
        self.status_label.setText("状态: 运行中")

    def on_stop(self):
        self.send_command.emit(self.protocol.cmd_sig_stop())
        self.status_label.setText("状态: 停止")