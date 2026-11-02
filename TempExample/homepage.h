String homePagePart1 = F(R"=====( 
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>IOT project Room Climate Regulator</title>
    <link href="adam_style.css" rel="stylesheet">
    <link href="outputs.html" rel="next">
</head>
<body>
    <var test=ret()></var>
    <!--Header-->
    <div class="container">
        
        <div id="title">Room Climate Regulator</div>
        <hr>
        </div>  
        
    <!--info-->    
        <h3>About</h3>
        <p>This page lets you set the target temperature and humidity for you room.</p>
    </div>
    <hr>
    
    <div class="controles">
        <h3>Controller inputs</h3>
        <div class="flexbox grid-container">
        <div>
            <div class="setting">target temperature</div>

            <button onclick="coupT()">increse</button><button onclick="codownT()">reduce</button>
            <br>
            <span id="cels">Degrees 15C</span>
            <br><br>
            <div class="setting">target humidity</div>
            <button onclick="coupH()">increse</button><button onclick="codownH()">reduce</button>
            <br>
            <span id="hums">Humidity 45%</span>

            <hr>
            <span id="warnings">Warnings: none</span>
            <hr>
            <input type="submit" class="set" value="Set" onclick="set()">
        </div>
        </div>
    </div>
    </h>
    </div>
    </div>
    

    
    <script src="adam_sub.js"></script>
</body>
</html>
)=====");






String homePagePart2 = F(R"=====( 
<style>
.wrap{ 
 width: 80%;
 margin: 50px auto;
 display: flex;
 flex-direction: column;
 gap: 20px;
 border: 2px blue solid;
  background-color: rgba(82, 219, 112, 0.575)
}
.size{
    text-align: left;
}
.controles{
    border: 2px black solid;
    margin: 5px; 
}
th,td{
    border: 2px black solid;
    margin: 5px;
    text-align: left;
}
.container {
    position: relative;
    text-align: center;
    color: black;
}
.flexbox{
    width:100%;
    margin-bottom:10px;
    display: flex;
    justify-content: space-between; 
}
.grid-container{
    display: grid;
    grid-template-columns:.5fr .5fr .5fr;
    grid-template-rows:  .2fr .6fr .2fr;
    gap: 10px;
    column-gap:25px;
    background-color: rgb(142, 136, 165);
}
a{
  text-decoration: none;
  color: white;

}
.set{
    width: 150px;
    height: 60px;
}
.container {
   position:sticky;
   text-align: center;
   color: black;
 }
 .size{
  margin-top: 40px;
  margin-right: 70px;
 }
 #cels{
  background-color: white;
  border: 2px solid black;
 }
 #hums{
  background-color: white;
  border: 2px solid black;
 }
 #title{
   background-color: antiquewhite;
   font-size: xx-large;
   font-family:'Gill Sans', 'Gill Sans MT', Calibri, 'Trebuchet MS', sans-serif ;
 }
.setting{
  margin: 5px;
  margin-bottom: 2;

}
 #celsus{
  background-color: white;
  border: 2px solid black;
 }
  #humids{
  background-color: white;
  border: 2px solid black;
  }
  #inside{
    column-span: .5fr;
    border: 2PX SOLID black;
  }
  #outside{
    column-span: .5fr;
    border: 2PX SOLID black;
  }
  #common{
    -ms-grid-row-span: 1fr;
    border: 2PX SOLID black;
  }
  #warning{
    align-content: center;
    text-align: center;
  }
</style>
)=====");


String homePagePart3 = F(R"=====( 
<script>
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
    window.location.replace("outputs.html");  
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

function ret(){
    fetch(postMessage|"10.66.107.97",JSON.stringify(DATA));
    
    return char;
}

</script>
)=====");



String homePageAlt = F(R"=====(
    <!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Device monitoring</title>
    <link href="adam.html" rel="prev">
</head>
<body>
<div class="container">
        
        <div id="title">Room Climate Regulator</div>
        <hr>
        </div>  
        
    <!--info-->    
        <h3>About</h3>
        <p>This page lets you monitor the values of all the sensors and climate regulators.</p>
    </div>
    <hr>
        <div class="controles">
        <h3>Sensors</h3>
        <div class="flexbox grid-container">
        
            <div id="inside">
            <div class="setting">Temperature</div>
            <span id="celsusin">Internal: 15C</span>
            <br><br>
            <div class="setting">Humidity</div>
            <span id="humidsin">Internal: 45%</span>  
            </div>
            
            <div id="outside">
            <div class="setting">Temperature</div>
            <span id="celsusin">External: 15C</span>
            <br><br>
            <div class="setting">Humidity</div>
            <span id="humidsin">External: 45%</span>   
            <br><br>
            </div>


            <div id="common">
            <div class="setting">Carbon sensor</div>
            <span id="carbon">PPM: 0</span>
                <br><br>
            <div class="setting">Fan</div>
            <span id="humidsin">Status: OFF</span>
            <br>
            <span id="">Speed: 0 RPM</span>
            <br><br>
            <div class="setting">Window</div>
            <span id="win_ang">Open by: 0 degrees</span>
            <br><br>
            <div class="setting">Heater</div>
            <span id="heater"> Status:  OFF</span>
            </div>

            <hr>
            <span id="warning">Warnings: none</span>
            <hr>
            <input type="submit" class="set" value="return to settings" onclick="retur()">
        </div>
    </div>
    </h>
    </div>
    </div>
</body>
    )=====");