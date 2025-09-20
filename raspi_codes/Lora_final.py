from time import sleep
from datetime import datetime
from SX127x.LoRa import *
from SX127x.board_config import BOARD
import threading
import http.server
import socketserver
import sys

BOARD.setup()

class LoRaRcvCont(LoRa):
    def __init__(self, verbose=False):
        super(LoRaRcvCont, self).__init__(verbose)
        self.set_mode(MODE.SLEEP)
        self.set_dio_mapping([0] * 6)

    def start(self):
        self.reset_ptr_rx()
        self.set_mode(MODE.RXCONT)
        while True:
            sleep(.5)
            rssi_value = self.get_rssi_value()
            status = self.get_modem_status()
            sys.stdout.flush()
            
    def on_rx_done(self):
        self.clear_irq_flags(RxDone=1)
        payload = self.read_payload(nocheck=True)
        if len(payload) > 0 and payload[1] == 0x02:
            with open(received.txt, a) as file:
                mesg = payload[3:]
                file.write(datetime.now().strftime(%Y-%m-%d %H:%M:%S) +   + bytes(mesg).decode() + n)
                
            self.set_mode(MODE.SLEEP)
            self.reset_ptr_rx()
            self.set_mode(MODE.RXCONT) 


# Function to start the HTTP server
def run_http_server():
    PORT = 8000
    handler = http.server.SimpleHTTPRequestHandler
    with socketserver.TCPServer((, PORT), handler) as httpd:
        print(fServing files at http://localhost:{PORT})
        httpd.serve_forever()


# Main function to run LoRa and HTTP server
if __name__ == __main__:
    # Start the HTTP server in a separate thread
    server_thread = threading.Thread(target=run_http_server, daemon=True)
    server_thread.start()

    # Initialize and configure LoRa
    lora = LoRaRcvCont(verbose=False)
    lora.set_mode(MODE.STDBY)
    lora.set_freq(433)  # Set frequency to 433 MHz
    lora.set_bw(BW.BW125)  # Bandwidth: 125 kHz
    lora.set_pa_config(pa_select=1)  # Set PA

    try:
        lora.start()
    except KeyboardInterrupt:
        sys.stdout.flush()
        print()
        sys.stderr.write(KeyboardInterruptn)
    finally:
        sys.stdout.flush()
        print()
        lora.set_mode(MODE.SLEEP)
        BOARD.teardown()

