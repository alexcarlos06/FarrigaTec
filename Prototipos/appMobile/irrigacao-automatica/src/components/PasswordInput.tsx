import React, { useState } from 'react';
import { TextInput } from 'react-native-paper';

interface PasswordInputProps {
  label: string;
  value: string;
  onChangeText: (text: string) => void;
}

const PasswordInput: React.FC<PasswordInputProps> = ({ label, value, onChangeText }) => {
  const [secureText, setSecureText] = useState(true);

  return (
    <TextInput
      label={label}
      value={value}
      onChangeText={onChangeText}
      secureTextEntry={secureText}
      right={
        <TextInput.Icon
          name={secureText ? 'eye-off' : 'eye'}
          onPress={() => setSecureText(!secureText)}
        />
      }
    />
  );
};

export default PasswordInput;
