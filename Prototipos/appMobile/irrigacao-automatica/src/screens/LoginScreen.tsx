import React, { useState } from 'react';
import { View, StyleSheet, Alert } from 'react-native';
import { Text, TextInput, Button } from 'react-native-paper';
import { StackNavigationProp } from '@react-navigation/stack';
import { RootStackParamList } from '../navigation/AppNavigator';
import PasswordInput from '../components/PasswordInput';

type LoginScreenNavigationProp = StackNavigationProp<RootStackParamList, 'Login'>;

interface Props {
  navigation: LoginScreenNavigationProp;
}

const LoginScreen: React.FC<Props> = ({ navigation }) => {
  const [usuario, setUsuario] = useState('');
  const [senha, setSenha] = useState('');

  const handleLogin = () => {
    if (usuario === 'Farrigatec' && senha === 'F@tec1234') {
      navigation.navigate('Devices');
    } else {
      Alert.alert('Erro', 'Usuário ou senha inválido.');
    }
  };

  return (
    <View style={styles.container}>
      <Text style={styles.title}>FarrigaTec</Text>
      <Text style={styles.subtitle}>Irrigação automática com responsabilidade</Text>
      <TextInput
        label="Usuário"
        value={usuario}
        onChangeText={setUsuario}
        style={styles.input}
        placeholder="Usuário"
      />
      <PasswordInput
        label="Senha"
        value={senha}
        onChangeText={setSenha}
        style={styles.input}
      />
      <Button mode="contained" onPress={handleLogin}>
        Entrar
      </Button>
    </View>
  );
};

export default LoginScreen;

const styles = StyleSheet.create({
  container: {
    flex: 1,
    padding: 20,
    justifyContent: 'center',
  },
  title: {
    fontSize: 32,
    textAlign: 'center',
  },
  subtitle: {
    fontSize: 16,
    textAlign: 'center',
    marginBottom: 40,
  },
  input: {
    marginBottom: 20,
  },
});
