import React, { useState, useEffect } from 'react';
import { View, StyleSheet, ScrollView, Alert } from 'react-native';
import { Text, TextInput, Button } from 'react-native-paper';
import AsyncStorage from '@react-native-async-storage/async-storage';

const ConfigurationScreen: React.FC = () => {
  const [wsUrl, setWsUrl] = useState('');
  const [irrigarLigado, setIrrigarLigado] = useState('{ "type": "evento", "target": "irrigar", "value": true }');
  const [irrigarDesligado, setIrrigarDesligado] = useState('{ "type": "evento", "target": "irrigar", "value": false }');

  useEffect(() => {
    const loadConfigurations = async () => {
      const wsUrlValue = (await AsyncStorage.getItem('wsUrl')) || '';
      const ligado = (await AsyncStorage.getItem('irrigarLigado')) || irrigarLigado;
      const desligado = (await AsyncStorage.getItem('irrigarDesligado')) || irrigarDesligado;

      setWsUrl(wsUrlValue);
      setIrrigarLigado(ligado);
      setIrrigarDesligado(desligado);
    };

    loadConfigurations();
  }, []);

  const saveConfigurations = async () => {
    await AsyncStorage.setItem('wsUrl', wsUrl);
    await AsyncStorage.setItem('irrigarLigado', irrigarLigado);
    await AsyncStorage.setItem('irrigarDesligado', irrigarDesligado);
    Alert.alert('Sucesso', 'Configurações salvas com sucesso!');
  };

  return (
    <ScrollView contentContainerStyle={styles.container}>
      <Text style={styles.header}>Configuração</Text>

      <View style={styles.section}>
        <Text style={styles.sectionTitle}>Conexão</Text>
        <TextInput
          label="URL WebSocket"
          value={wsUrl}
          onChangeText={setWsUrl}
          style={styles.input}
          placeholder="https://example.com/"
        />
      </View>

      <View style={styles.section}>
        <Text style={styles.sectionTitle}>Eventos</Text>

        <TextInput
          label="IrrigarLigado"
          value={irrigarLigado}
          onChangeText={setIrrigarLigado}
          style={styles.input}
          multiline
        />

        <TextInput
          label="IrrigarDesligado"
          value={irrigarDesligado}
          onChangeText={setIrrigarDesligado}
          style={styles.input}
          multiline
        />
      </View>

      <Button mode="contained" onPress={saveConfigurations}>
        Salvar Configurações
      </Button>
    </ScrollView>
  );
};

export default ConfigurationScreen;

const styles = StyleSheet.create({
  container: {
    padding: 20,
  },
  header: {
    fontSize: 24,
    textAlign: 'center',
    marginBottom: 20,
  },
  section: {
    marginBottom: 30,
  },
  sectionTitle: {
    fontSize: 18,
    marginBottom: 10,
  },
  input: {
    marginBottom: 20,
  },
});
