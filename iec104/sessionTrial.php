
<?php

echo "<script>alert('Loading php');</script>";
echo "<script>
        alert('Loading javascript');

            sessionStorage.setItem('sessionID', '111');

            location.href = 'second.html';

        </script>";
?>
<!DOCTYPE html>
<html>
    <head>
        <script>
            alert('Loading javascript')
            function clickCounter() {
                sessionStorage.setItem('sessionID', '111')

                location.href = 'second.html'
            }
        </script>
    </head>
    <body>
        <p><button onclick="clickCounter()" type="button">Click me!</button></p>
        <div id="result"></div>
        <p>Click the button to see the counter increase.</p>
        <p>
            Close the browser tab (or window), and try again, and the counter is
            reset.
        </p>
    </body>
</html>
