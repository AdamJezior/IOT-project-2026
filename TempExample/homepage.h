String homePagePart_home = F(R"=====(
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
    <div class="container">
        
       
    <!--info-->    
        <h3>About</h3>
        <p>This section lets you monitor the values of all the sensors and climate regulators.</p>
    </div>
    <hr>
        <div class="controles">
        <h3>Sensors</h3>
        <div class="flexbox grid-container">
        
            <div id="inside">
            <div class="setting">Temperature</div>
            <span id="celsusin">Internal: 
)=====");
                 
String homePagePart_inc = F(R"=====(
                C</span>
            <br><br>
            <div class="setting">Humidity</div>
            <span id="humidsin">Internal: 
)=====");

String homePagePart_inh = F(R"=====( 
                %</span>  
            <br><br>
            <div class="setting">Temperature</div>
            <span id="celsusin">External: 
)=====");
        
String homePagePart_exc = F(R"=====( 
                C</span>
            <br><br>
            <div class="setting">Humidity</div>
            <span id="humidsin">External: 
)=====");

String homePagePart_exh = F(R"=====(
                %</span>   
            <br><br>
            </div>
            <div id="common">
            <div class="setting">Carbon sensor</div>
            <span id="carbon">PPM: 
)=====");

String homePagePart_CO2 = F(R"=====( 
            </span>
                <br><br>
            <div class="setting">Fan</div>
            <span id="humidsin">Status: 
 )=====");
 
 String homePagePart_fan = F(R"=====(
            </span>
            <br>
            <span id="">Speed: 
)=====");

String homePagePart_rpm = F(R"=====(  
                RPM</span>
            <br><br>
            <div class="setting">Window</div>
            <span id="win_ang">Open by: 
)====="); 

String homePagePart_winDeg = F(R"=====(                
                degrees</span>
            <br><br>
            <div class="setting">Heater</div>
            <span id="heater"> Status:  
)=====");

String homePagePart_heat = F(R"=====(         
            </span>
            </div>
            <span id="warning">Warnings: none</span>
            </div>
    </div>
    </h>
    </div>
    </div>
</body>
</html>
)=====");


String homePagePart_css = F(R"=====( 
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