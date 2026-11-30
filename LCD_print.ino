void LCD_prep(String a, int b){


LCD_print();
}


void LCD_print(String a,String b){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(a);
    lcd.setCursor(0,1);
    lcd.print(b);
    return;
}