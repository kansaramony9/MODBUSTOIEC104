<?php
// $urlName = basename($_SERVER['REQUEST_URI']);
// $val = explode("/", $urlName);

?>

<aside class="main-sidebar">

  <section class="sidebar">
    <div class="user-panel">
      <div class="pull-left image">

      </div>
      <div class="pull-left info">

      </div>
    </div>


    <!-- Sidebar Menu -->
    <ul class="sidebar-menu" data-widget="tree">
      <li class="header">
        <font size=3% color="white">Welcome &nbsp;&nbsp;&nbsp; </font>
        <font size=3% color="dark-green"></font>
      </li>
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "home.php") {echo "active";} else {echo "";}?>'>
        <a href="home.php">
          <i class="fa fa-home"></i>
          <span>Home</span>
        </a>
      </li>
      
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "digitalOutput.php") {echo "active";} else {echo "";}?>'>
        <a href="digitalOutput.php">
          <i class="fa fa-server"></i>
          <span>Digital Output</span>
        </a>
      </li>

      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "digitalInput.php") {echo "active";} else {echo "";}?>'>
        <a href="digitalInput.php">
          <i class="fa fa-tachometer"></i>
          <span>Digital Input</span>
        </a>
      </li>
      
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "reboot.php") {echo "active";} else {echo "";}?>'>
        <a href="reboot.php">
          <i class="fa fa-refresh"></i>
          <span>Reboot</span>
        </a>
      </li>
    </ul>
    <!-- /.sidebar-menu -->
  </section>
  <!-- /.sidebar -->
</aside>
<script>
  pageName = "<?php echo basename($_SERVER['PHP_SELF']); ?>";
  if(["system_devicename.php","system_systemtime.php","system_management.php"].indexOf(pageName) !== -1){
    $("#sub-menu").addClass("treeview active menu-open");
  }else{
    $("#sub-menu").addClass("treeview");
  }

</script>