import React from 'react';
import { View, Text, StyleSheet, TouchableOpacity } from 'react-native';

const DeviceScreen = () => {
  return (
    <View style={styles.container}>
      {/* Dispositivo Card */}
      <View style={styles.deviceCard}>
        <Text style={styles.deviceName}>FarrigaTec</Text>
        <Text style={styles.deviceStatus}>Status: Ativo</Text>
        <TouchableOpacity style={styles.powerButton}>
          <Text style={styles.powerButtonTextOn}>ON</Text>
        </TouchableOpacity>
        <TouchableOpacity style={styles.powerButton}>
          <Text style={styles.powerButtonTextOff}>Off</Text>
        </TouchableOpacity>
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f0f0f0',
    padding: 20,
  },
  deviceCard: {
    backgroundColor: '#2e7d32',
    padding: 20,
    borderRadius: 10,
    marginBottom: 20,
    alignItems: 'center',
  },
  deviceName: {
    color: '#fff',
    fontSize: 24,
    fontWeight: 'bold',
  },
  deviceStatus: {
    color: '#fff',
    fontSize: 16,
  },
  powerButton: {
    backgroundColor: '#fff',
    borderRadius: 50,
    padding: 10,
    marginTop: 10,
  },
  powerButtonTextOn: {
    color: '#d32f2f',
    fontSize: 16,
    fontWeight: 'bold',
  },
  powerButtonTextOff: {
    color: '#d32f2f',
    fontSize: 16,
    fontWeight: 'bold',
  }
});

export default DeviceScreen;
