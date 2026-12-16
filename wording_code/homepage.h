String homePagePart_home = F(R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Device monitoring</title>
    <link href="adam_style.css" rel="stylesheet">
    <link href="adam.html" rel="prev">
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
            <div class="setting">Internal Temperature:</div> 
                <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/1?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=20&title=Internal+Temperature&type=line&xaxis=Time&yaxis=Temp+%28C%29"></iframe>
            </span>
            <br><br>
            <div class="setting">Internal Humidity:</div>
                <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/2?bgcolor=%23ffffff&color=%23d62020&dynamic=true&max=100&min=0&results=20&title=Internal+Humidity&type=line&xaxis=Time&yaxis=Humidity+%28%25%29"></iframe>
            </span>  
            <br><br>
            <div class="setting">External Temperature:</div>
                <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/8?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=20&title=External+Temperature&type=line&xaxis=Time&yaxis=Temp+%28C%29"></iframe>
                </span>
            <br><br>
            <div class="setting">External Humidity:</div>
                <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/7?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=20&title=External+Humidity&type=line&xaxis=Time&yaxis=Humidity+%28%25%29"></iframe>
                </span>   
            <br><br>
            </div>


            <div id="common">
            <div class="setting">Carbon sensor</div>
            <span id="carbon"> 
                    <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/3?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=20&title=CO2+Sensor&type=line&xaxis=Time&yaxis=CO2+%28PPM%29"></iframe>
            </span>
                <br><br>
            <div id="">Fan speed:<div>
                <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/5?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=20&title=Fan+speed&type=line&xaxis=Time&yaxis=speed+%28RPM%29"></iframe>
                </span>
            <br><br>
            <div id="">Light level:<div>
            <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/charts/4?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=20&title=Light+Sensor&type=line&xaxis=Time&yaxis=Light+%28UV+scale%29"></iframe>
            </span>
            <br><br>
            <div class="setting">Heater status:</div>
                <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3599952/widgets/1343728"></iframe>
            </span>
            
    </div>
    </h>
    </div>
    </div>
</body>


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