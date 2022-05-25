<?php
?>
<style>
.scrollup{
    width:50px;
    height:50px;
    opacity:0.7;
    position:fixed;
    bottom:50px;
    right:50px;
    display:none;
    text-indent:-9999px;
    background: url('dist/img/top.png') no-repeat;
	background-size: 50px 50px;
}
</style>
<script>
$(document).ready(function(){ 
 
        $(window).scroll(function(){
            if ($(this).scrollTop() > 100) {
                $('.scrollup').fadeIn();
            } else {
                $('.scrollup').fadeOut();
            }
        }); 
 
        $('.scrollup').click(function(){
            $("html, body").animate({ scrollTop: 0 }, 600);
            return false;
        });
 
    });
	</script>
	<a href="#" class="scrollup"></a>