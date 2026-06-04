"""通信协议处理"""
import struct


class ProtocolHandler:
    """PC端协议封装"""
    
    # 命令码
    CMD_SET_WAVE_TYPE = 0x01
    CMD_SET_FREQ = 0x02
    CMD_SET_AMPLITUDE = 0x03
    CMD_SET_DC_OFFSET = 0x04
    CMD_SIG_START = 0x05
    CMD_SIG_STOP = 0x06
    CMD_SCOPE_CONFIG = 0x10
    CMD_SCOPE_START = 0x11
    CMD_SCOPE_STOP = 0x12
    
    FRAME_HEADER = 0xAA
    FRAME_SIZE = 8
    
    def _make_frame(self, cmd: int, param1: int = 0, param2: int = 0) -> bytes:
        """构建命令帧"""
        frame = bytearray(self.FRAME_SIZE)
        frame[0] = self.FRAME_HEADER
        frame[1] = cmd
        frame[2] = 0  # 数据长度
        frame[3] = (param1 >> 8) & 0xFF
        frame[4] = param1 & 0xFF
        frame[5] = (param2 >> 8) & 0xFF
        frame[6] = param2 & 0xFF
        # 校验和：前7字节累加
        frame[7] = sum(frame[:7]) & 0xFF
        return bytes(frame)
    
    def cmd_set_wave_type(self, wave_type: int) -> bytes:
        return self._make_frame(self.CMD_SET_WAVE_TYPE, wave_type)
    
    def cmd_set_freq(self, freq_hz: int) -> bytes:
        return self._make_frame(self.CMD_SET_FREQ, freq_hz)
    
    def cmd_set_amplitude(self, amp: int) -> bytes:
        return self._make_frame(self.CMD_SET_AMPLITUDE, amp)
    
    def cmd_set_dc_offset(self, offset: int) -> bytes:
        return self._make_frame(self.CMD_SET_DC_OFFSET, offset)
    
    def cmd_sig_start(self) -> bytes:
        return self._make_frame(self.CMD_SIG_START)
    
    def cmd_sig_stop(self) -> bytes:
        return self._make_frame(self.CMD_SIG_STOP)
    
    def cmd_scope_config(self, sample_rate: int, trigger_mode: int = 0) -> bytes:
        return self._make_frame(self.CMD_SCOPE_CONFIG, sample_rate, trigger_mode)
    
    def cmd_scope_start(self, points: int = 1024) -> bytes:
        return self._make_frame(self.CMD_SCOPE_START, points)
    
    def cmd_scope_stop(self) -> bytes:
        return self._make_frame(self.CMD_SCOPE_STOP)