


var STARTTIME,IDLETIME,MAXTIMEOUT=1; //session variables

if (typeof(Storage) !== "undefined") {
  
	STARTTIME= localStorage.getItem("starttime");
	if(STARTTIME==null || STARTTIME==NaN){
		alert('You cannot access page without login');
		window.location="index.html";
	}
	IDLETIME=0;
	
	console.log('starttime:'+STARTTIME);
	

} else {
	alert("Sorry, your browser does not support Web Storage...");
}
//whenever user clicks the idle time is reset to zero
$(document).ready(function(){
  $(document).mousedown(function(event){
    IDLETIME=0;
  });
});

//-------------------------UPDATING FLAG ON USER ACTION OR AJAX CALLS------------------
$(document).ready(function(){
  $( "button,a" ).click(function(){
	updateLastSessionTime('htmltag');
  });
  
});

$.ajaxSetup({// updates session-timestamp on every ajax call
    beforeSend: function() {
        
    },
    complete:function(){
		updateLastSessionTime('ajaxcall');
	}
});

function updateLastSessionTime(funcName){
	var d=new Date();
	var time = d.getTime();
	if(funcName=='signout'){
		time=time-(MAXTIMEOUT*60*1000);//subtracting by MAXTIMEOUT minutes;
	}
	
	//var time = dateTimeFormat();
	
	console.log(time);
	var sino=4//0 for ending session
	
	
	$.ajax({
		url: "../controller/session.py?sino="+sino+"&time="+time,
		success: function(data, status){
			
			if(data!='Done')
			{	//if new values of digital out are not updated
				
				console.log('Error UPDATING');
				
			}else{
				console.log('UPDATED');
				
			}
			
		}
	});
}
//-------------------------UPDATING FLAG ENDS HERE------------------



function sessionTimeout(){
	//------------------for single user session----------------------------
	
	setInterval(function(){ // checks every second for session timeout
		IDLETIME=IDLETIME+1;
		if(IDLETIME>(MAXTIMEOUT*60)){ //HERE 600 = 10*60=10 minutes  
			endSession(); //ends session if idle for a long time
		}
	}, 1000);
	//------------------for single user session----------------------------
	//-------------------for multiple user sessions----------------------	
		// var endtime=new Date();
		// endtime=endtime.getTime();
		// var diff=timedifference(STARTTIME,endtime);
		
		// if(diff>10){  
			// localStorage.setItem("sessionTimeout","1");
			// window.location = 'index.html';
		// }
	//-------------------for multiple user sessions ends----------------------
	//}, 1000);	
}
//calculates timedifference and returns in minutes with 2 floating point


function timedifference(dt1,dt2){
	var diff =(dt2 - dt1) / 1000; 
	diff /= 60;
	return diff.toFixed(2);
}

function endSession(){
	var sino=4,sessionflag=0;//0 for ending session
	waitingDialog.show('Signing Out....');		
	$.ajax({
		url: "controller/session.py?sino="+sino+"&time="+sessionflag,
		success: function(data, status){
			waitingDialog.hide();
			if(data!='Done')
			{	//if new values of digital out are not updated
				
				alert('Error Signing Out');
				
			}else{
				alert('Session Timeout');
				window.location = 'index.html';
			}
			
		}
	});
}
//-------if required then add signout() function to signout button on html webpage
function signout() {
	localStorage.clear();
	window.location = 'index.html';
}

/* For future use get timeformat in "dd/mm/yyyy hh:mm:ss"
	function dateTimeFormat(){
	var dt=new Date();
	
	yyyy=dt.getFullYear();
	mm=dt.getMonth()+1;
	dd=dt.getDate();
	hr=dt.getHours();
	min=dt.getMinutes();
	sec=dt.getSeconds();
	
	var dateformat=dd+'/'+mm+'/'+yyyy+' '+hr+':'+min+':'+sec;
	
	return dateformat;
}*/
