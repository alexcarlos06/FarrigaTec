import asyncio
import customtkinter as ctk
import websockets
import threading
import tkinter.messagebox as tkmb
import json
import os
from datetime import datetime

class WebSocketClientApp(ctk.CTk):
    def __init__(self):
        super().__init__()

        self.title("WebSocket Client")
        self.geometry("800x650")  # Tamanho inicial da tela

        self.config_file = "config.json"
        self.load_configuration()

        self.label = ctk.CTkLabel(self, text="Mensagens Recebidas", font=("Arial", 18))
        self.label.pack(pady=10)

        # Indicador de conexão
        self.connection_status = ctk.CTkLabel(self, text="Desconectado", font=("Arial", 14), fg_color="red", width=150)
        self.connection_status.pack(pady=10)

        # Campo de entrada para URL
        self.url_entry = ctk.CTkEntry(self, placeholder_text="URL do servidor WebSocket", width=700)
        self.url_entry.pack(pady=10)
        self.url_entry.insert(0, self.uri)  # Insere a URL salva
        self.url_entry.bind("<Return>", self.on_enter_url)  # Ativar reconexão ao pressionar Enter

        # Tornar a Textbox somente leitura e ajustável
        self.textbox_frame = ctk.CTkFrame(self)
        self.textbox_frame.pack(expand=True, fill='both', pady=10)
        
        self.textbox = ctk.CTkTextbox(self.textbox_frame, width=700, height=300)
        self.textbox.pack(expand=True, fill='both')
        self.textbox.configure(state='disabled')

        self.entry = ctk.CTkEntry(self, placeholder_text="Digite sua mensagem aqui", width=700)
        self.entry.pack(pady=10)
        self.entry.bind("<Return>", self.on_enter_message)  # Enviar mensagem ao pressionar Enter

        self.send_button = ctk.CTkButton(self, text="Enviar", command=self.send_message, width=300)
        self.send_button.pack(pady=10)

        self.reconnect_button = ctk.CTkButton(self, text="Reconectar", command=self.reconnect, width=300)
        self.reconnect_button.pack(pady=10)

        self.protocol("WM_DELETE_WINDOW", self.on_closing)

        self.websocket = None

        # Iniciar a conexão WebSocket em um thread separado
        threading.Thread(target=self.run_websocket_client, daemon=True).start()

    def load_configuration(self):
        if os.path.exists(self.config_file):
            with open(self.config_file, 'r') as file:
                config = json.load(file)
                self.uri = config.get("uri", "ws://localhost:12345")
        else:
            self.uri = "ws://localhost:12345"

    def save_configuration(self):
        with open(self.config_file, 'w') as file:
            json.dump({"uri": self.uri}, file)

    def run_websocket_client(self):
        asyncio.run(self.listen())

    async def listen(self):
        self.uri = self.url_entry.get()
        self.save_configuration()
        try:
            async with websockets.connect(self.uri) as websocket:
                self.websocket = websocket
                self.update_connection_status(connected=True)
                while True:
                    try:
                        message = await websocket.recv()
                        self.display_message(f"Servidor: {message}")
                    except websockets.ConnectionClosed:
                        self.update_connection_status(connected=False)
                        break
        except Exception as e:
            self.update_connection_status(connected=False)
            self.show_error(f"Erro ao conectar: {e}")

    def send_message(self):
        if self.websocket is not None:
            try:
                message = self.entry.get()
                asyncio.run(self.websocket.send(message))
                self.display_message(f"Você: {message}")
                self.entry.delete(0, ctk.END)
            except Exception as e:
                self.show_error(f"Erro ao enviar mensagem: {e}")
        else:
            self.show_error("Não conectado ao servidor.")

    def display_message(self, message):
        timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')  # Formatar data e hora
        log_message = f"{timestamp} -> {message}"
        self.textbox.configure(state='normal')  # Permitir edição para inserir a mensagem
        self.textbox.insert(ctk.END, f"{log_message}\n")
        self.textbox.configure(state='disabled')  # Bloquear edição novamente
        self.textbox.see(ctk.END)  # Scroll automático para a última linha

    def update_connection_status(self, connected):
        if connected:
            self.connection_status.configure(text="Conectado", fg_color="green")
        else:
            self.connection_status.configure(text="Desconectado", fg_color="red")

    def reconnect(self):
        threading.Thread(target=self.run_websocket_client, daemon=True).start()

    def on_enter_message(self, event):
        self.send_message()

    def on_enter_url(self, event):
        self.reconnect()

    def on_closing(self):
        if self.websocket is not None:
            asyncio.run(self.websocket.close())
        self.destroy()

    def show_error(self, message):
        tkmb.showerror("Erro", message)

if __name__ == "__main__":
    app = WebSocketClientApp()
    app.mainloop()
