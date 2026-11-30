var c=15,v=45 , warn=0, char='a', hums, tems;
var counterT=parseInt(c);
var counterH=parseInt(v);

function coupT()
{
    if(counterT>=45){
        document.getElementById("cels").innerHTML="Degrees 45C";
        warnings('T',45);
    }
    else{
    ++counterT;
    document.getElementById("cels").innerHTML="Degrees "+counterT+"C";
    warnings('a',0);
    }
}
function codownT()
{
    if(counterT<=12){
        document.getElementById("cels").innerHTML="Degrees 12C";
        warnings('T',12);
    }
    else{
    --counterT;
    document.getElementById("cels").innerHTML="Degrees "+counterT+"C";
    warnings('a',0);
    }
}
function coupH()
{
    if(counterH>=90){
        document.getElementById("hums").innerHTML="Humidity 90%";
        warnings('H',90);
    }
    else{
    counterH+=5;
    document.getElementById("hums").innerHTML="Humidity "+counterH+"%";
    warnings('a',0);
    }
}
function codownH()
{
    if(counterH<=10){
        document.getElementById("hums").innerHTML="Humidity 10%";
        warnings('H',10);
    }
    else{
    counterH-=5;
    document.getElementById("hums").innerHTML="Humidity "+counterH+"%";
    warnings('a',0);
    }
}

function warnings(char, warn){
    if(char=='T'){
        if(warn==12){
            document.getElementById("warnings").innerHTML="Temperature alert: \nTemperature cannot be set below 12 degrees celcius";
        }
        else if(warn==45){
            document.getElementById("warnings").innerHTML="Temperature alert: \nTemperature cannot be set above 45 degrees celcius";
        }
        else{
            document.getElementById("warnings").innerHTML="Unexpected Temp error";
            char='a';
            return;
        }
        c=15;
    }
    else if(char=='H'){
        if(warn==90){
            document.getElementById("warnings").innerHTML="Humidity alert: \nHumidity connot be set above 90%";
        }
        else if(warn==10){
            document.getElementById("warnings").innerHTML="Humidity alert: \nHumidity cannot be set below 10%";
        }
        else{
            document.getElementById("warnings").innerHTML="Unexpected Humidity error";
            char='a';
            return;
        }
        v=45;
    }
    else{
        document.getElementById("warnings").innerHTML="Warnings: none";
    }
    char='a';
    
}

function set(){
    tems=counterT, hums=counterH;
    //send function use sentT and sentH 
}

function retur(){
    window.location.replace("adam.html");
}
var celcius_in=0.0, humidity_in=0, carbon=0, fan=Boolean, fan_s=0, uv=0, celcius_out=0.0, humidity_out=0, window=0, heat=Boolean;

function celsus(){
    document.getElementById("celsusin").innerHTML=celcius_in;
}
function humids(){

}
function control(){

}
function uv(){

}
function carbon(){
    
}
function warning(){
    var war;
    //get function
    switch(war){
    case (1):{document.getElementById("warning").innerHTML="Warnings: temperature internaly high";}
    case (2):{document.getElementById("warning").innerHTML="Warnings: temperature internaly low";}

    case (3):{document.getElementById("warning").innerHTML="Warnings: humidity internaly high";}
    case (4):{document.getElementById("warning").innerHTML="Warnings: humidity internaly low";}

    case (5):{document.getElementById("warning").innerHTML="Warnings: carbon dioxide warning";}
    case (6):{document.getElementById("warning").innerHTML="Warnings: carbon dioxide alarm";}

    default:
        document.getElementById("warning").innerHTML="Warnings: none";
    }
}


async function getData() {
  const url = "https://10.66.107.97";
  try {
    const response = await fetch(url);
    if (!response.ok) {
      throw new Error(`Response status: ${response.status}`);
    }

    const result = await response.json();
    console.log(result);
  } catch (error) {
    console.error(error.message);
  }
}

async function send_data(){
const response = await fetch("https://10.66.107.97", {
  method: "POST",
  body: JSON.stringify({ temperature: counterT }),
  body: JSON.stringify({ humidity: counterH }),
});
}