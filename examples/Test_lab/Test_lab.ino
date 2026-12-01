
struct FieldStatusControl
{
  bool pushState;
  bool pushOldState = false;
  bool buttonState;
  bool buttonOldState = false;
  uint8_t fieldNumber;
  uint8_t selectedFieldNumber;
  uint8_t inputStatus;
  uint8_t outputStatus;
};

struct Int16FieldValueControl
{
  uint8_t status;
  int16_t viewValue;
  int16_t inTempValue;
  int16_t outTempValue;
  int16_t intUstValue;
  int16_t outUstValue;
};

Int16FieldValueControl field1;
FieldStatusControl fieldStatus1;

void setup()
{
}

void loop()
{
  fieldStatus1.fieldNumber = 1;
  fieldStatus1.selectedFieldNumber = 1;

  checkFieldStatusControl(fieldStatus1);
}

void checkFieldValueInt16Control(Int16FieldValueControl &field)
{
  if ((field.status == 0) || (field.status == 1))
  {
    field.viewValue = field.intUstValue;
    field.outTempValue = field.intUstValue;
    field.outUstValue = field.intUstValue;
    return;
  }
  if (field.status == 2)
  {
    field.viewValue = field.inTempValue;
    field.outTempValue = field.inTempValue;
    field.outUstValue = field.intUstValue;
    return;
  }
  if (field.status == 3)
  {
    field.viewValue = field.inTempValue;
    field.outTempValue = field.inTempValue;
    field.outUstValue = field.inTempValue;
    return;
  }
}

void checkFieldStatusControl(FieldStatusControl &field)
{
  if (field.fieldNumber != field.selectedFieldNumber)
  {
    field.outputStatus = 0;
    return;
  }
  if (field.inputStatus == 0)
  {
    field.outputStatus = 1;
    return;
  }
  if (field.pushState)
  {
    if (!field.pushOldState)
    {
      field.pushOldState = true;
      if (field.inputStatus == 1)
      {
        field.outputStatus = 2;
        return;
      }
      if (field.inputStatus == 2)
      {
        field.outputStatus = 1;
        return;
      }
    }
  }
  else
  {
    if (field.pushOldState)
    {
      field.pushOldState = false;
    }
  }

  //--------

  if (field.buttonState)
  {
    if (!field.buttonOldState)
    {
      field.buttonOldState = true;
      if (field.inputStatus == 2)
      {
        field.outputStatus = 3;
        return;
      }
    }
  }
  else
  {
    if (field.buttonOldState)
    {
      field.buttonOldState = false;
      if (field.inputStatus == 3)
      {
        field.outputStatus = 1;
        return;
      }
    }
  }
}