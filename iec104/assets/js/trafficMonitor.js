const NOT_AVAILABLE =
    '<span class="badge badge-pill badge-secondary">Not Available</span>'

var INTERVAL_ID = null
function updateDropdown(dropdownId, result) {


    selectOption = new Option('Select', '', true, false)
    $('#' + dropdownId).empty() //clearing previous device list

    $('#' + dropdownId)
        .append(selectOption)
        .trigger('change')




    Object.keys(result).map(function (value, index, array) {
        console.log(result[value])
        newOption = new Option(result[value], value, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user

        $('#' + dropdownId)
            .append(newOption)
            .trigger('change')

    })
}

function onModelChange(selectObject) {
    const value = selectObject.value;

    INTERVAL_ID ? clearInterval(INTERVAL_ID) : ''

    $('#trafficMonitorTable').DataTable().clear().draw()

    $.ajax({
        dataType: 'json',
        type: 'post',
        data: {
            ajaxTrafficMonitor: "getSlaveId",
            model_details_id: value,
        },
        success: function (result) {
            console.log(result)
            updateDropdown('tmSlaveId', result)

            //onFunctionTypeChange('eftype', 'edtype', 'ellimit', 'eulimit')
        },
    })

}


function initializeTable(tableID, tableData) {
    var dataset = new Array()
    showData = Object.keys(tableData).map(value => {

        row = tableData[value]

        var startAddress, nodeAddress, value, totalReg


        nodeAddress = row.rowid
        startAddress = row.sadd
        parameterList = row.parameter_list
        totalReg = row.len
        // totalReg = row.data_format > 3 ? row.len / 2 : row.len
        value = 0

        nodes = Array.from({
                length: totalReg,
            },
            (ele, index) => [nodeAddress, startAddress++, parameterList[index], value]
        )

        dataset = [...dataset, ...nodes] //merges two array
    })
    // console.log(tableID)
    console.log(dataset)

    setDatatableProperty(tableID, dataset)
    //$('#' + id).DataTable({ data: [] })
}

//initialize modbus and iec104 table
function setDatatableProperty(id, dataset) {
    var tbody = $('#' + id + ' tbody')

    console.log(dataset);

    dataset.length === 0 ?
        $('#' + id).DataTable({
            data: [],
        }) :
        $('#' + id).DataTable({
            destroy:true,
            data: dataset,
            columns: [{
                    title: 'Row Id',
                },
                {
                    title: 'Address',
                },
                {
                    data: null,
                    title: 'Parameter Name',
                    render: function (data, type, full, meta) {

                        if (!data) {
                            return
                        }

                        //For Use Action Activity return user name who performed this action
                        return data[2] ?
                            data[2] : NOT_AVAILABLE
                    },
                },
                {
                    title: 'Value',
                },
            ],
        })
}

//ajax call to get data from text file and updates to table at specific interval
function updateTable(tableID, colID) {
    var table = $('#' + tableID).DataTable()
    //table.destroy();
    // $(table.column(2).nodes()).fadeIn("fast");
    // table
    //     .column(colID)
    //     .data()
    //     .unique()
    //     .map(nodeAddress => {
    //         //fire ajax call for particular node address to get data from .txt file
    //         ;
    fileName = $('#tmSlaveId').val() + '.txt'
    $.ajax({
        url: 'data_text/' + fileName,
        success: function (result) {
            // alert(result)
            if (result === 'fail') {
                return
            }

            var resultArrayIndex = 0
            
            console.log(result)

            resultArray = result.toLowerCase().includes('error') ?
                '' :
                result.split(',')

            table
                .rows()
                .every(function (rowIdx, tableLoop, rowLoop) {
                    var data = this.data()
                    // console.log(data[colID])
                    var value = data[colID]
                   
                        //console.log(rowIdx + "," + value + "," + nodeAddress)

                        table
                            .cell({
                                row: rowIdx,
                                column: 3,
                            })
                            .data(
                                resultArray === '' ?
                                'null' :
                                parseFloat(
                                    resultArray[
                                        resultArrayIndex++
                                    ]
                                ).toFixed(2)
                            ).draw
                    
                }).draw
        },
    })
    // })
    /* 
   *Old code getting data from text file using php by ajax calling 
  table
        .column(colID)
        .data()
        .unique()
        .map(nodeAddress => {
            //fire ajax call for particular node address to get data from .txt file
            $.ajax({
                method: 'post',
                data: {
                    ajaxTrafficMonitor: 'getDataToMonitor',
                    id: tableID.includes('modbus')
                        ? 'id' + nodeAddress
                        : nodeAddress,
                },
                success: function (result) {
                    // alert(result)
                    if (result === 'fail') {
                        return
                    }

                    var resultArrayIndex = 0
                    console.log(`node address:: ${nodeAddress}`)
                    console.log(result)

                    resultArray = result.toLowerCase().includes('error')
                        ? ''
                        : result.split(',')

                    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
                        var data = this.data()
                        // console.log(data[colID])
                        var value = data[colID]
                        if (data[colID] === nodeAddress) {
                            //console.log(rowIdx + "," + value + "," + nodeAddress)

                            table
                                .cell({
                                    row: rowIdx,
                                    column: 2,
                                })
                                .data(
                                    resultArray === ''
                                        ? 'null'
                                        : resultArray[resultArrayIndex++]
                                ).draw
                        }
                    }).draw
                },
            })
        })
*/
    //$(table.column(2).nodes()).fadeOut('fast')
}

$(function () {

    // disabling page reload onform submit and adds model
    $('#trafficMonitorForm').on('submit', function (event) {


        event.preventDefault()

        //retrieves form value
        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxTrafficMonitor',
            value: 'getAllModbusStr',
        })

        INTERVAL_ID ? clearInterval(INTERVAL_ID) : ''
        //ajax call to add model
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues,
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not add model device.')
                } else {
                    data = JSON.parse(data)
                    //reloads table
                    initializeTable('trafficMonitorTable', data)
                    INTERVAL_ID = setInterval(() => {
                        updateTable('trafficMonitorTable', 0)
                    }, 1000)
                }
            },
        })
    })
    // $.ajax({
    //     dataType: 'json' /* enable this to get json */ ,
    //     type: 'post',
    //     data: {
    //         //to differentiate ajax call for php
    //         ajaxTrafficMonitor: 'getAllDetails',
    //     },
    //     success: function (data) {
    //         console.log(data)
    //         if (data === 'fail') {
    //             alert('Could not delete modbus device.')
    //         } else {
    //             //reloads table
    //             initializeTable('modbusMappingTable', data)
    //             // initializeTable('iec104MapppingTable', data['IEC104_Table'])

    //             // setInterval(() => {
    //             //     updateTable('modbusMappingTable', 0)
    //             // }, 1000)
    //             // setInterval(() => {
    //             //     updateTable('iec104MapppingTable', 1)
    //             // }, 1000)
    //         }
    //     },
    // })
})