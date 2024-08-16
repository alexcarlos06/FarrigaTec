import customtkinter as ctk
import tkinter as tk
from tkinter import messagebox, Canvas
import paho.mqtt.client as paho
from paho import mqtt
from datetime import datetime

# Função para tratar a conexão
def on_connect(client, userdata, flags, rc, properties=None):
    print("CONNACK recebido com código %s." % rc)
    for topic in topics:
        client.subscribe(topic, qos=1)
    for topic in sensor_topics:
        client.subscribe(topic, qos=1)
    for topic in status_topics:
        client.subscribe(topic, qos=1)

# Função para tratar as mensagens recebidas
def on_message(client, userdata, msg):
    timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
    message = f"[{timestamp}] {msg.topic}: {msg.payload.decode('utf-8')}\n"
    
    if any(topic in msg.topic for topic in status_topics):
        status_text.configure(state="normal")
        status_text.insert('1.0', message)
        status_text.configure(state="disabled")
    elif any(topic in msg.topic for topic in sensor_topics):
        sensor_text.configure(state="normal")
        sensor_text.insert('1.0', message)
        sensor_text.configure(state="disabled")
    else:
        general_text.configure(state="normal")
        general_text.insert('1.0', message)
        general_text.configure(state="disabled")
    
    # Atualiza o indicador visual de irrigação
    if "irrigando" in msg.topic:
        update_irrigation_indicator(msg.payload.decode('utf-8').lower() == 'true')

def update_irrigation_indicator(is_irrigating):
    color = "green" if is_irrigating else "red"
    canvas.itemconfig(circle, fill=color)

# Função para enviar mensagens
def send_message():
    topic = topic_combobox.get()
    message = message_entry.get()
    qos = int(qos_combobox.get())
    if topic and message:
        client.publish(topic, payload=message, qos=qos)
        messagebox.showinfo("Informação", "Mensagem enviada!")
        message_entry.delete(0, tk.END)
    else:
        messagebox.showwarning("Atenção", "Por favor, preencha ambos os campos de tópico e mensagem.")

# Função para enviar mensagem de controle manual
def toggle_manual(var, topic_suffix):
    state = var.get()
    topic = f"{MACADRESSESP}/usa{topic_suffix}"
    message = "true" if state else "false"
    client.publish(topic, payload=message, qos=1)

# Configuração inicial do cliente MQTT
client = paho.Client(client_id="", userdata=None, protocol=paho.MQTTv5)
client.on_connect = on_connect
client.on_message = on_message
client.tls_set(tls_version=mqtt.client.ssl.PROTOCOL_TLS)
client.username_pw_set("irrigaHorta", "Irriga@horta2024")
client.connect("55ec0d36e5114bd0a9853f6f173935a5.s1.eu.hivemq.cloud", 8883)

# Função para iniciar o loop MQTT em segundo plano
def start_mqtt_loop():
    client.loop_start()

# Tópicos disponíveis
MACADRESSESP = "B0A73228E458"
topics = ["limiarUmidadeDoAr", "limiarTemperatura", "limiarUmidadeDoSolo", "usaUmidadeDoAr", "usaTemperatura", "usaChuva", "usaUmidadeDoSolo", "usaManual", "irrigar"]
topics = [f"{MACADRESSESP}/{topic}" for topic in topics]

# Tópicos adicionais para monitoramento
additional_topics = ["temperatura", "umidadeDoAr", "umidadeDoSolo", "chuva", "irrigando"]
sensor_topics = [f"{MACADRESSESP}/{topic}" for topic in additional_topics]

# Tópicos para monitoramento de status
status_topics = [f"{MACADRESSESP}/{topic}/status" for topic in additional_topics]

# Interface CustomTkinter
ctk.set_appearance_mode("System")
ctk.set_default_color_theme("blue")

root = ctk.CTk()
root.title("MQTT Interface")

# Divisão da tela
frame_top = ctk.CTkFrame(root)
frame_bottom = ctk.CTkFrame(root)
frame_top.grid(row=0, column=0, padx=10, pady=10, sticky="nsew")
frame_bottom.grid(row=1, column=0, padx=10, pady=10, sticky="nsew")

# Configurar a expansão das linhas e colunas
root.grid_rowconfigure(0, weight=1)
root.grid_rowconfigure(1, weight=0)
root.grid_columnconfigure(0, weight=1)
frame_top.grid_rowconfigure(1, weight=1)
frame_top.grid_columnconfigure(0, weight=1)
frame_top.grid_columnconfigure(1, weight=1)
frame_top.grid_columnconfigure(2, weight=1)

# Área de mensagens recebidas dividida
status_label = ctk.CTkLabel(frame_top, text="Status dos Sensores")
status_label.grid(row=0, column=0, padx=5, pady=5, sticky="w")
status_text = ctk.CTkTextbox(frame_top, width=300, height=400)
status_text.grid(row=1, column=0, padx=5, pady=5, sticky="nsew")

sensor_label = ctk.CTkLabel(frame_top, text="Leituras dos Sensores")
sensor_label.grid(row=0, column=1, padx=5, pady=5, sticky="w")
sensor_text = ctk.CTkTextbox(frame_top, width=300, height=400)
sensor_text.grid(row=1, column=1, padx=5, pady=5, sticky="nsew")

general_label = ctk.CTkLabel(frame_top, text="Mensagens Gerais")
general_label.grid(row=0, column=2, padx=5, pady=5, sticky="w")
general_text = ctk.CTkTextbox(frame_top, width=300, height=400)
general_text.grid(row=1, column=2, padx=5, pady=5, sticky="nsew")

# Indicador visual para o estado de irrigação
irrigation_label = ctk.CTkLabel(frame_bottom, text="Estado da Irrigação:")
irrigation_label.grid(row=0, column=0, padx=5, pady=5, sticky="e")
canvas = Canvas(frame_bottom, width=20, height=20)
canvas.grid(row=0, column=1, padx=5, pady=5, sticky="w")
circle = canvas.create_oval(5, 5, 20, 20, fill="red")  # Inicialmente apagado (vermelho)

# Área de envio de mensagens
send_message_label = ctk.CTkLabel(frame_bottom, text="Enviar Mensagem")
send_message_label.grid(row=1, column=0, columnspan=2, pady=5, sticky="w")

topic_label = ctk.CTkLabel(frame_bottom, text="Tópico:")
topic_label.grid(row=2, column=0, padx=5, pady=5, sticky="e")
topic_combobox = ctk.CTkComboBox(frame_bottom, values=topics, width=300)
topic_combobox.grid(row=2, column=1, padx=5, pady=5, sticky="w")

message_label = ctk.CTkLabel(frame_bottom, text="Mensagem:")
message_label.grid(row=3, column=0, padx=5, pady=5, sticky="e")
message_entry = ctk.CTkEntry(frame_bottom, width=300)
message_entry.grid(row=3, column=1, padx=5, pady=5, sticky="w")

qos_label = ctk.CTkLabel(frame_bottom, text="QoS:")
qos_label.grid(row=4, column=0, padx=5, pady=5, sticky="e")
qos_combobox = ctk.CTkComboBox(frame_bottom, values=["0", "1", "2"], width=300)
qos_combobox.grid(row=4, column=1, padx=5, pady=5, sticky="w")
qos_combobox.set("0")  # Define o valor padrão para 0

send_button = ctk.CTkButton(frame_bottom, text="Enviar", command=send_message)
send_button.grid(row=5, column=0, columnspan=2, pady=10)

# Toggle Switches para controle manual dos tópicos com prefixo "usa"
manual_vars = {}
usa_topics = ["UmidadeDoAr", "Temperatura", "Chuva", "UmidadeDoSolo", "Manual"]
for idx, topic_suffix in enumerate(usa_topics):
    var = tk.BooleanVar(value=True)
    manual_vars[topic_suffix] = var
    switch_label = ctk.CTkLabel(frame_bottom, text=f"Usa {topic_suffix}")
    switch_label.grid(row=6 + idx, column=2, padx=5, pady=5, sticky="w")
    switch = ctk.CTkSwitch(frame_bottom, variable=var,
                           command=lambda v=var, ts=topic_suffix: toggle_manual(v, ts))
    switch.grid(row=6 + idx, column=3, padx=5, pady=5, sticky="w")

# Ajusta as colunas para que se expandam igualmente
frame_bottom.grid_columnconfigure(0, weight=1)
frame_bottom.grid_columnconfigure(1, weight=1)
frame_bottom.grid_columnconfigure(2, weight=1)
frame_bottom.grid_columnconfigure(3, weight=1)

# Iniciar o loop MQTT
start_mqtt_loop()

# Iniciar o loop da interface Tkinter
root.mainloop()
