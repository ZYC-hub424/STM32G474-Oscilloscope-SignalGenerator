"""示波器显示控件"""
from PyQt5.QtWidgets import QWidget, QVBoxLayout, QHBoxLayout, QGroupBox, QLabel, QGridLayout
from PyQt5.QtCore import Qt
import pyqtgraph as pg
import numpy as np


class ScopeWidget(QWidget):
    def __init__(self, parent=None):
        super().__init__(parent)
        self.waveform_data = np.zeros(1024)
        self.init_ui()

    def init_ui(self):
        layout = QVBoxLayout(self)
        
        # 标题
        title = QLabel("示波器")
        title.setStyleSheet("font-size: 16px; font-weight: bold; padding: 5px;")
        title.setAlignment(Qt.AlignCenter)
        layout.addWidget(title)
        
        # 波形显示
        self.plot_widget = pg.GraphicsLayoutWidget()
        self.plot = self.plot_widget.addPlot(title="波形显示")
        self.plot.setLabel('left', '电压', units='V')
        self.plot.setLabel('bottom', '时间', units='ms')
        self.plot.showGrid(x=True, y=True, alpha=0.3)
        self.plot.setYRange(0, 3.5)
        self.curve = self.plot.plot(pen=pg.mkPen(color='c', width=2))
        layout.addWidget(self.plot_widget)
        
        # 测量信息
        info_group = QGroupBox("测量信息")
        info_layout = QGridLayout(info_group)
        
        self.lbl_freq = QLabel("频率: -- Hz")
        self.lbl_pp = QLabel("峰峰值: -- V")
        self.lbl_avg = QLabel("平均值: -- V")
        self.lbl_rms = QLabel("有效值: -- V")
        
        info_layout.addWidget(self.lbl_freq, 0, 0)
        info_layout.addWidget(self.lbl_pp, 0, 1)
        info_layout.addWidget(self.lbl_avg, 1, 0)
        info_layout.addWidget(self.lbl_rms, 1, 1)
        layout.addWidget(info_group)

    def update_waveform(self, data):
        """更新波形显示"""
        if len(data) == 0:
            return
            
        self.waveform_data = np.array(data, dtype=float)
        # 转换ADC值到电压 (0~4095 -> 0~3.3V)
        voltage = self.waveform_data * 3.3 / 4095.0
        
        # 时间轴 (假设采样率100kHz)
        dt = 1.0 / 100000  # 10us per sample
        time = np.arange(len(voltage)) * dt * 1000  # 转换为ms
        
        self.curve.setData(time, voltage)
        
        # 计算测量值
        if len(voltage) > 1:
            vpp = np.max(voltage) - np.min(voltage)
            vavg = np.mean(voltage)
            vrms = np.sqrt(np.mean(voltage**2))
            
            self.lbl_pp.setText(f"峰峰值: {vpp:.3f} V")
            self.lbl_avg.setText(f"平均值: {vavg:.3f} V")
            self.lbl_rms.setText(f"有效值: {vrms:.3f} V")

    def process_data(self, data: bytes):
        """处理从串口接收的数据帧"""
        # 简化处理：直接解析数据
        # 实际需要根据协议解析帧头、校验等
        if len(data) < 4:
            return
            
        # 查找帧头
        if data[0] != 0xBB:
            return
            
        data_len = data[1]
        status = data[2]
        
        # 提取采样数据
        sample_count = data_len // 2
        samples = []
        for i in range(sample_count):
            if 3 + i * 2 + 1 < len(data):
                val = (data[3 + i * 2] << 8) | data[3 + i * 2 + 1]
                samples.append(val)
        
        if samples:
            self.update_waveform(samples)