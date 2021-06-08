
<?php

$th1 = "<tr>
<th>Row id</th>
<th>Toggle</th>
<th>GPIO No</th>
<th>Description</th>
<th>Status</th>
<th>Action</th>
</tr>";
$tr1 = '<tr>';
if (empty($doList)) {
    $tr1 = '';
}
foreach ($doList as $rowid => $r4) {
    $status = "Off";
if($r4['status'] === 1){
    $status = "On";
}
// $q6 = "select dtype from function_type where srno='" . $r4['fun'] . "'";
    // $re5 = $db->query($q6);
    // $r6 = $re5->fetchArray(SQLITE3_ASSOC);
    // $q9 = "select dtype from data_format where srno='" . $r4['data_format'] . "' ";
    // $re6 = $db->query($q9);
    // $r9 = $re6->fetchArray(SQLITE3_ASSOC);
    $tr1 .= '<td>' . $r4['rowid'] . '</td>
<td>
<div class="checkbox">
    <input type="checkbox"  data-toggle="toggle" id="gpioToggle" 
    data-gpio-no="gpio'.$r4['gpio'] .'"
    data-onstyle="success"
     data-offstyle="danger">
</div>
</td>
<td>' . $r4['gpio'] . '</td>
<td>' . $r4['description'] . '</td>
<td>' . $status . '</td>
<td class="text-center">
<a  title="Edit" data-toggle="modal" data-target="#editDOModal" data-keyboard="false" style="cursor: pointer" onclick="getDODetails(\'' . $r4['rowid'] . '\')" >
<i class="fa fa-edit" style="font-size:25px;padding-top:5px;padding-right:20px"></i>
</a>

</td>
';
    $tr1 .= '</tr>';
}
$tblView = '<table id="digitalOutTable" class="table table-bordered table-striped" width="100%">
<thead>' . $th1 . '</thead>
<tbody>' . $tr1 . ' </tbody>
</table>';

/*<div class="toggle btn btn-success" data-toggle="toggle" style="width: 58px; height: 34px;"><input type="checkbox" id="gpioToggle" data-gpio-no="gpio'.$r4['gpio'] .'" checked="" data-toggle="toggle" data-onstyle="success" data-offstyle="danger" title="toggle"><div class="toggle-group"><label class="btn btn-success toggle-on">On</label><label class="btn btn-danger active toggle-off">Off</label><span class="toggle-handle btn btn-default"></span></div></div>*/