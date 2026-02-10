import React from 'react';
import { createStackNavigator } from '@react-navigation/stack';
import LoginScreen from '../screens/LoginScreen';
import DevicesScreen from '../screens/DevicesScreen';
import ConfigurationScreen from '../screens/ConfigurationScreen';

export type RootStackParamList = {
  Login: undefined;
  Devices: undefined;
  Configuration: undefined;
};

const Stack = createStackNavigator<RootStackParamList>();

const AppNavigator = () => {
  return (
    <Stack.Navigator initialRouteName="Login">
      <Stack.Screen name="Login" component={LoginScreen} options={{ headerShown: false }} />
      <Stack.Screen name="Devices" component={DevicesScreen} options={{ title: 'Dispositivos' }} />
      <Stack.Screen name="Configuration" component={ConfigurationScreen} options={{ title: 'Configuração' }} />
    </Stack.Navigator>
  );
};

export default AppNavigator;
