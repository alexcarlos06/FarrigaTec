import React, { useState, useEffect, useRef } from 'react';
import { View, StyleSheet, ScrollView, KeyboardAvoidingView, Alert } from 'react-native';
import { Text, Button, TextInput } from 'react-native-paper';
import AsyncStorage from '@react-native-async-storage/async-storage';
import { StackNavigationProp } from '@react-navigation/stack';
import { RootStackParamList } from '../navigation/AppNavigator';

type DevicesScreenNavigationProp = StackNavigationProp<RootStackParamList, 'Devices'>;

interface Props {
  navigation: DevicesScreenNavigationProp;
}

const DevicesScreen: React.FC<Props> = ({ navigation }) => {
  const [wsUrl, setWsUrl] = useState('');
  const socketRef = useRef<WebSocket | null>(null); // Usar useRef para armazenar o WebSocket
  const [receivedMessages, setReceivedMessages] = useState<string[]>([]);
  const [sendMessage, setSendMessage] = useState('');
  const [irrigarLigado, setIrrigarLigado] = useState('');
  const [irrigarDesligado, setIrrigarDesligado] = useState('');

  useEffect(() => {
    let isMounted = true; // Flag para verificar se o componente está montado

    const loadConfigurations = async () => {
      const wsUrlValue = (await AsyncStorage.getItem('wsUrl')) || '';
      const ligado = (await AsyncStorage.getItem('irrigarLigado')) || '';
      const desligado = (await AsyncStorage.getItem('irrigarDesligado')) || '';

      if (isMounted) {
        setWsUrl(wsUrlValue);
        setIrrigarLigado(ligado);
        setIrrigarDesligado(desligado);

        if (wsUrlValue) {
          // Estabelece a conexão com o WebSocket
          socketRef.current = new WebSocket(wsUrlValue);

          socketRef.current.onopen = () => {
            console.log('Conectado ao servidor WebSocket.');
          };

          socketRef.current.onmessage = (event) => {
            // Atualiza o estado apenas se o componente estiver montado
            if (isMounted) {
              setReceivedMessages((prevMessages) => [...prevMessages, event.data]);
            }
          };

          socketRef.current.onerror = (error) => {
            console.error('Erro no WebSocket:', error);
            Alert.alert('Erro', 'Não foi possível conectar ao WebSocket.');
          };

          socketRef.current.onclose = () => {
            console.log('Conexão com o WebSocket fechada.');
          };
        } else {
          Alert.alert('Erro', 'URL do WebSocket não configurada.');
        }
      }
    };

    loadConfigurations();

    return () => {
      // Limpa a conexão quando o componente for desmontado
      isMounted = false;
      if (socketRef.current) {
        socketRef.current.close();
      }
    };
  }, []);

  const sendMessageToWebSocket = (message: string) => {
    if (socketRef.current && socketRef.current.readyState === WebSocket.OPEN) {
      socketRef.current.send(message);
    } else {
      Alert.alert('Erro', 'WebSocket não está conectado.');
    }
  };

  const handleIrrigarOn = () => {
    sendMessageToWebSocket(irrigarLigado);
  };

  const handleIrrigarOff = () => {
    sendMessageToWebSocket(irrigarDesligado);
  };

  const handleSendMessage = () => {
    sendMessageToWebSocket(sendMessage);
    setSendMessage('');
  };

  return (
    <KeyboardAvoidingView style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.title}>Dispositivos</Text>
        <Button icon="cog" onPress={() => navigation.navigate('Configuration')}>
          Configuração
        </Button>
      </View>

      <View style={styles.buttonsContainer}>
        <Button mode="contained" onPress={handleIrrigarOn} style={styles.button}>
          Irrigar On
        </Button>
        <Button mode="contained" onPress={handleIrrigarOff} style={styles.button}>
          Irrigar Off
        </Button>
      </View>

      <Text style={styles.label}>Mensagens Recebidas:</Text>
      <ScrollView style={styles.messagesContainer}>
        {receivedMessages.map((msg, index) => (
          <Text key={index}>{msg}</Text>
        ))}
      </ScrollView>

      <TextInput
        label="Enviar Mensagem"
        value={sendMessage}
        onChangeText={setSendMessage}
        style={styles.input}
      />
      <Button mode="contained" onPress={handleSendMessage}>
        Enviar
      </Button>
    </KeyboardAvoidingView>
  );
};

export default DevicesScreen;

const styles = StyleSheet.create({
  container: {
    flex: 1,
    padding: 20,
    backgroundColor: '#fff',
  },
  header: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center',
  },
  title: {
    fontSize: 24,
  },
  buttonsContainer: {
    flexDirection: 'row',
    justifyContent: 'space-around',
    marginVertical: 20,
  },
  button: {
    flex: 1,
    marginHorizontal: 5,
  },
  label: {
    fontSize: 18,
    marginBottom: 10,
  },
  messagesContainer: {
    flex: 1,
    marginBottom: 20,
  },
  input: {
    marginBottom: 10,
  },
});
