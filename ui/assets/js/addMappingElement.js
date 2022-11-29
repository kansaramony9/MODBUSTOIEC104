let MAX_ALLOWED_IEC104_POINTS = 16
var ROWS_PER_COLUMN = 10
const MAX_MAPPING_COLUMNS = 5

function getModbusAddressarray(startAdd, len, dataFormatName) {
    let modbusAddrArr

    /* Selecting only lower byte address for 32 bit  Data format like Int32,float,etc.. */
    if (
        !dataFormatName.includes('Binary') &&
        !dataFormatName.includes('Signed Int16') &&
        !dataFormatName.includes('Unsigned Int16')
    ) {
        modbusAddrArr = range(startAdd, startAdd + len * 2 - 1).filter(
            (val1, index1) => index1 % 2 == 0
        )
    } else {
        modbusAddrArr = range(startAdd, startAdd + len - 1)
    }
    return modbusAddrArr
}

function showStructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).show()
    $(`#${formId} #structuredBlockPonts`).show()
    $(`#${formId} #unstructuredBlock`).hide()
}
function showUnstructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).hide()
    $(`#${formId} #structuredBlockPonts`).hide()
    $(`#${formId} #unstructuredBlock`).show()
}

$(function () {
    /* Show/Hide Structured/Unstructed address & points input field */
    // $('#objslaveaddtype,#eslaveadd').on('change', function () {
    //     const val = $(this).val()
    //     const formId = $(this).closest('form').attr('id')
    //     const modalId = $(this).closest('div.modal.fade').attr('id')
    //     console.log(`obj addr type selected : ${val}`)
    //     console.log()
    //     console.log($(`#${modalId} #structuredBlock`))
    //     console.log($(`#${modalId} #unstructuredBlock`))
    //     if (val == 1) {
    //         console.log('Showing Structed & Hiding Unstructed 1')
    //         showStructuredBlock(formId)
    //     } else {
    //         console.log('Showing Unstructed & Hiding Structed 0')
    //         showUnstructuredBlock(formId)
    //     }
    // })

    /**
     * On click event for Add Map button shown for Unstructured address type block
     * Appends Row for given formid
     */
    $('form #addModbusIEC104AddrBtn').on('click', function (e) {
        e.preventDefault()
        console.log('addipport  element clicked')
        const formId = $(this).closest('form').attr('id')
        console.log(formId)
        appendMappingAddressElement(formId)
    })

    /**
     * On click event for delete button shown across each row created for Unstructured address type block
     * Removes the row across which delete button is clicked.
     * Changes the row id of all the rows next to it and reshifts them to
     */
    $('form #modbusIEC104AddrMapDiv').on('click', '.deleteBtn', function (e) {
        e.preventDefault()
        console.log('deleteing')
        const deletedRowId =
            +$(this).attr('data-id') /* Getting Row id to delete*/
        const formId = $(this).closest('form').attr('id')
        const slaveType = getSelected104SlaveType(formId)
        /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
        const isDoublePoint =
            slaveType >= 4 && slaveType <= 6 && !isDoubleAsSingle(formId)
        const prevColId = +$(this)
            .closest('div[data-col-id]')
            .attr('data-col-id')

        console.log(deletedRowId)
        console.log(
            $(`#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${deletedRowId}`)
        )
        /* Deleting Row */
        $(
            `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${prevColId} #addrMapRow_${deletedRowId}`
        ).remove()

        /* Getting total row length */
        const totalMappingRows = $(
            `#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`
        ).length

        /* Showing Add button if the rows left is less than MAX Allowed */
        if (totalMappingRows < MAX_ALLOWED_IEC104_POINTS) {
            console.log('Showing ADD Button.')
            $(`#${formId} #addModbusIEC104AddrBtn`).prop('disabled', false)
            $(`#${formId} #addModbusIEC104AddrBtn`).show()
        }
        console.log(totalMappingRows)

        if (totalMappingRows < 1) {
            /* If no rows are present then add row by default */
            appendMappingAddressElement(formId)
        } else if (deletedRowId < MAX_ALLOWED_IEC104_POINTS) {
            /**
             * If deleted row id is not the last one.
             *
             */
            // $(`#${formId} #addModbusIEC104AddrBtn`).show()
            // $(`#${formId} div[id^=addrMapRow_2] input[id="modbus_p0_2"]`).attr({
            //     id: 'modbus_p0_1',
            //     name: 'modbus_p0_1',
            // })
            // $(`#${formId} div[id^=addrMapRow_2] input[id="iec1042"]`).attr({
            //     id: 'iec1041',
            //     name: 'iec1041',
            // })
            // $(`#${formId} div[id^=addrMapRow_2]`).attr({
            //     id: 'addrMapRow_1',
            //     'data-row-id': '1',
            // })

            // console.log($(`#${formId} #modbusIEC104AddrMapDiv`).children())

            // console.log('---------------------------------')
            // console.log(
            //     $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`)
            // )
            // let ttt = 0

            /**
             * Iterating throught each row div block shown here.
             * Changing rowid of all the rows greater than the current deleted row by decrementing with 1.
             * Also shifting them by 1 previous to the row
             * */
            $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).each(
                (index, ele) => {
                    const currentRowId = +$(ele).attr('data-row-id')
                    const currentColId = +$(ele)
                        .closest('div[data-col-id]')
                        .attr('data-col-id')
                    // const currentColId = Math.ceil(currentRowId/ROWS_PER_COLUMN)
                    /* new rowid is current loop index + 1 since row id starts from 1 and index from 0 */
                    const newRowId = index + 1

                    /**
                     * New column id from new row id to which the current row will be shifted to.
                     * Using ceiling value i.e. if value is 4.3 then final value is 5.
                     * As
                     */
                    const newColId = Math.ceil(newRowId / ROWS_PER_COLUMN)

                    console.log(
                        `row id : ${currentRowId} ,colid : ${currentColId}`
                    )

                    /* Skip the rows that are previous to deleted row */
                    if (currentRowId < deletedRowId) {
                        return
                    }
                    // console.log($(ele).find('span'))

                    /* CHANGING ALL CURRENT ROW's no from DIV BLOCK, INPUT's NAME AND ID attribute /

                    /**
                     *  Changing row no. of input name and id attribute's of modbus point 1 
                     *  where index in eq(index) starts from 0.
                     * */
                    $(ele)
                        .find(':input:eq(0)')
                        .attr({
                            id: 'modbus_p0_' + newRowId,
                            name: 'modbus_p0_' + newRowId,
                        })

                    /* Changing main row div block row no  */
                    $(ele).attr({
                        id: 'addrMapRow_' + newRowId,
                        'data-row-id': newRowId,
                    })

                    /* Changing row no of delete button */
                    $(ele).find('.deleteBtn').attr({
                        id: newRowId,
                        'data-id': newRowId,
                    })

                    /* Updating modbus point 1 row index*/
                    $(ele).find('span').text(newRowId)
                    console.log($(ele).find('span'))

                    if (isDoublePoint) {
                        /* For Double Point */

                        /* Changing row no of second input element i.e. modbus point 2 */
                        $(ele)
                            .find(':input:eq(1)')
                            .attr({
                                id: 'modbus_p1_' + newRowId,
                                name: 'modbus_p1_' + newRowId,
                            })

                        /* Changing row no of 3rd input element i.e. iec104 address */
                        $(ele)
                            .find(':input:eq(2)')
                            .attr({
                                id: 'iec104_' + newRowId,
                                name: 'iec104_' + newRowId,
                            })
                    } else {
                        /* For Single Point */

                        /* Changing row no of 2rd input element i.e. iec104 address*/

                        $(ele)
                            .find(':input:eq(1)')
                            .attr({
                                id: 'iec104_' + newRowId,
                                name: 'iec104_' + newRowId,
                            })
                    }

                    /* If current col no and new column no to which current row is same then skip */
                    if (currentColId == newColId) {
                        return
                    }

                    /**
                     * Shifting rows from next column to previous column.
                     * If Row was the first in col no 3 then it is first
                     * added to its previous col i.e. col no 2 and then
                     * deleted from col no 3.
                     *  */

                    /* Deleting updated row from previous column */
                    $(
                        `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${currentColId} #addrMapRow_${currentRowId}`
                    ).remove()

                    /* Adding updated row to new column id */
                    $(
                        `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${newColId}`
                    ).append(ele)

                    // $(ele).find(':input:eq(0)')
                    // $(ele).find('nth').attr({
                    //         id: 'modbus_p0_'+index,
                    //         name: 'modbus_p0_1'+index,
                    //     })
                }
            ) //end of each

            // /* Deleting column */
            // if(totalMappingRows )
            console.log('-----------------')
        }
    })
})

/**
 * Creates row for inserting modbus address and iec104 address with predefined address calculated.
 * If modbus and iec104 address are available then will use that instead of predifined value
 * @param {*} formId
 * @param {*} iec104Address
 * @param {*} modbusPoint1
 * @param {*} modbusPoint2
 * @returns
 */
function appendMappingAddressElement(
    formId,
    iec104Address = null,
    modbusPoint1 = null,
    modbusPoint2 = null
) {
    const slaveType = getSelected104SlaveType(formId)
    const modbusData = getModbusPointsByRowId(
        'example1',
        0,
        getSelected104SlaveDevice(formId)
    )
    const isRegister =
        modbusData.length && modbusData[2].toLowerCase().includes('register')
            ? true
            : false
    const bitMaskingAvail = isBitMaskingEnabled(formId)
    const objAddrId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
    const isDoublePoint =
        slaveType >= 4 && slaveType <= 6 && !isDoubleAsSingle(formId)
            ? true
            : false

    let colId = 1

    /**
     * Getting total no. of rows created in Unstrucutured block .
     * Here div block contains multiple input text boxes having data attribute "data-row-id"
     * for each row.
     *  */
    let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv  div[data-row-id]`)
        .length
        ? +$(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).length
        : 0

    let htmlEle = ''

    // let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data(
    //     'id'
    // )
    //     ? +$(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).attr('data-id')
    //     : 0

    console.log('Total Rows before inserting : ' + totalRows)

    // if (totalRows == 0) {
    //     modbusAddress = $(`#${formId} #modbusAddress`).attr('data-modbus-addr')
    //     iec104Address = $(`#${formId} #${objAddrId}`).attr('data-object-address')
    // } else {
    //     modbusAddress = $(
    //         `#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${totalRows} #modbus_p0_${totalRows}`
    //     ).val()
    //     iec104Address = $(
    //         `#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${totalRows} #iec104_${totalRows}`
    //     ).val()
    // }

    /* Incrementing row count which acts as row no for next row to be appended */
    totalRows++

    /**
     * dividing total rows i.e. row no by maximum row count that is allowed per column
     * results in col no to which new row is to be added.
     * For e.g. TOTAL_ROWS allowed is 11 and TOTAL_COLUMNS are 5 then ROWS_PER_COLUMN is 3 (taking ceiling value of 2.5),
     * in that case if current row no is 4 then column no will be 4/3 = 1.333 i.e. 2 (ceiling value).
     */
    colId = Math.ceil(totalRows / ROWS_PER_COLUMN)

    if (isDoubleAsSingle(formId) || (slaveType >= 1 && slaveType <= 3)) {
        /* Single Point / Double Point as Single Point*/

        /**
         * If points not available then get next address to be used as predifined value in input element */

        if (iec104Address == null) {
            /**
             * 2nd arg is for the input no to which address is to be used
             * 0 = Modbus Point 1 Bit No
             * 1 = IEC104 Address
             * */
            modbusPoint1 = getNextAddress(formId, 0)
            iec104Address = getNextAddress(formId, 1)
        }
        htmlEle = getSinglePointHTMLEle(
            modbusPoint1,
            iec104Address,
            totalRows,
            formId
        )
    } else if (isDoublePoint) {
        /* Double Point */

        if (iec104Address == null) {
            /**
             * 2nd arg is for the input no to which address is to be used
             * 0 = Modbus Point 1 Bit No
             * 1 = Modbus Point 2 Bit No
             * 2 = IEC104 Address
             * */
            modbusPoint1 = getNextAddress(formId, 0)
            modbusPoint2 = getNextAddress(formId, 1, modbusPoint1)
            iec104Address = getNextAddress(formId, 2)
        }
        htmlEle = getDoublePointHTMLEle(
            modbusPoint1,
            modbusPoint2,
            iec104Address,
            totalRows,
            formId
        )
    } else {
        if (iec104Address == null) {
            /**
             * 2nd arg is for the input no to which address is to be used
             * 0 = Modbus Point 1 Coil/Register Address
             * 1 = IEC104 Address
             * */
            modbusPoint1 = getNextAddress(formId, 0)
            iec104Address = getNextAddress(formId, 1)
        }
        htmlEle = getAnalogHTMLEle(
            modbusPoint1,
            iec104Address,
            totalRows,
            formId
        )
    }

    // console.log(htmlEle)
    // $(`#${formId} #modbusIEC104AddrMapDiv`).find('div').last().css({
    //     'flex-direction': 'column-reverse',
    // })

    console.log(isMappingColumnPresent(formId, colId))
    /* Creating column for dividing rows in equal part if col is not created*/
    if (
        !isMappingColumnPresent(formId, colId) &&
        (totalRows % ROWS_PER_COLUMN == 1 || ROWS_PER_COLUMN == 1)
    ) {
        $(`#${formId} #modbusIEC104AddrMapDiv`).append(
            getColumnDivHTMLElements(
                colId,
                isDoublePoint,
                bitMaskingAvail,
                isRegister
            )
        )
    }

    $(`#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${colId}`).append(htmlEle)

    console.log('Total Rows after inserting : ' + totalRows)
    console.log($(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`))

    if (totalRows >= MAX_ALLOWED_IEC104_POINTS) {
        /* Hiding Add Button and disabling(even on hide if by chance pressed Enter Key while focusing on any of the input element will create new row) as no more rows are required to be added */
        console.log('MAX LIMIT REACHED! Hiding ADD Button.')
        $(`#${formId} #addModbusIEC104AddrBtn`).prop('disabled', true)
        $(`#${formId} #addModbusIEC104AddrBtn`).hide()
    } else {
        /* Showing and enabling Add button */
        $(`#${formId} #addModbusIEC104AddrBtn`).prop('disabled', false)
        $(`#${formId} #addModbusIEC104AddrBtn`).show()
    }

    return totalRows
}

/**
 * Generates rows for Unstructured type with given mapping details.
 * @param {*} res Contains data mappinf of modbus with iec104 address
 * @param {*} formId
 * @returns starting modbus address/bit no if single/double point & iec104 address
 */
function generateUnstrucuturedRowsForEditModal(res, formId) {
    clearAllMappings('editMapModalForm')

    let returnModbusAddress = null,
        returnStartBitNo = null,
        returnIEC104Address = null
    const mappedData = MODBUS_MAPPED_DATA.filter(
        obj => obj.rowid == res['device'] && obj.mapid == res['mapid']
    )
    const isBitMaskingEnabled = res['bit_masking'] == 1 ? true : false
    /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
    const isDoublePoint =
        +res['slave_type'] >= 4 &&
        +res['slave_type'] <= 6 &&
        !isDoubleAsSingle(formId)
            ? true
            : false
    const totalMappedPoints = +res['points']

    /* Getting starting modbus address/bit no if single/double point & iec104 address to be returned*/
    returnModbusAddress = mappedData[0]['modbus_addr']
    returnIEC104Address = mappedData[0]['object_address']

    if (isBitMaskingEnabled) {
        returnStartBitNo = mappedData[0]['bit_no']
    }

    // if (isDoublePoint) {
    //     totalMappedPoints = totalMappedPoints
    // }
    if (res['address_type'] == 0) {
        /* For Unstructured address type generate row with already mapped value to be changed */
        for (
            let i = 0, iec104Index = 0;
            iec104Index < totalMappedPoints;
            i++, iec104Index++
        ) {
            if (
                isBitMaskingEnabled &&
                (!isDoubleAsSingle(formId) || !isDoublePoint)
            ) {
                /*  Adding New Row for  Single Point / Double As Single */
                appendMappingAddressElement(
                    formId,
                    +mappedData[iec104Index]['object_address'],
                    +mappedData[i]['bit_no']
                )
            } else if (isDoublePoint) {
                /* Double Point Adding New Row */

                if (isBitMaskingEnabled) {
                    /* For Modbus Register's bit no as Double point */
                    appendMappingAddressElement(
                        formId,
                        +mappedData[i]['object_address'],
                        +mappedData[i]['bit_no'],
                        +mappedData[i + 1]['bit_no']
                    )
                } else {
                    /* For Modbus Coil address as Double point */
                    appendMappingAddressElement(
                        formId,
                        +mappedData[i]['object_address'],
                        +mappedData[i]['modbus_addr'] + 1,
                        +mappedData[i + 1]['modbus_addr'] + 1
                    )
                }

                /* Skipping next row as its bit no is already taken and object address is same for current and next row */
                i++
            } else {
                /* Modbus Address Adding New Row */
                appendMappingAddressElement(
                    formId,
                    +mappedData[iec104Index]['object_address'],
                    +mappedData[i]['modbus_addr'] + 1
                )
            }
        }
    }
    return [returnModbusAddress, returnStartBitNo, returnIEC104Address]
}

/**
 * Removes all rows from unstructured div block for given form id
 * @param {*} formId
 */
function clearAllMappings(formId) {
    $(`#${formId} #modbusIEC104AddrMapDiv`).empty()
}

/**
 * Sets maximum allowed iec104 points and starting address.
 * If modbus address is passed in 2nd argument then starting from address check for remaining points
 * @param {*} formId
 * @param {*} findModbusAddrPoints
 */
function setAllowedIEC104Points(formId, findModbusAddrPoints = null) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const slaveType = getSelected104SlaveType(formId)
    const selectedDevice = getSelected104SlaveDevice(formId)
    const iec104Points = getIEC104MaxPointsForSelectedType(formId)
    const addressType = getSelectedAddressType(formId)
    const bitMaskingBitId = 'modbusStartBitNo'
    /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
    const isDoublePoint =
        slaveType >= 4 && slaveType <= 6 && !isDoubleAsSingle(formId)
    const modbusData = getModbusPointsByRowId('example1', 0, selectedDevice)
    const isRegister =
        modbusData.length && modbusData[2].toLowerCase().includes('register')
            ? true
            : false

    console.log('Setting Allowed Max Points for device ' + selectedDevice)

    if (selectedDevice.includes('AI-') || selectedDevice.includes('DI-')) {
        /* For Analog/Digital input maximum iec104 points allowed is 1 */
        MAX_ALLOWED_IEC104_POINTS = 1
    } else {
        /* For Modbus */

        /**
         *  Getting first modbus address to be mapped and from their the number of points remaining
         * If modbus address is passed then start checking from their.
         * If that address is already mapped then return new address alongwith remaining points
         * */
        let [lastModbusAddr, remainingModbusPoints] =
            getModbusLastAddressAndRemainingPoints(
                formId,
                selectedDevice,
                findModbusAddrPoints
            )

        console.log('Remaining Points : ' + remainingModbusPoints)
        console.log('IEC104 Max points allowed : ' + iec104Points)

        /* If bitmasking is enabled */
        if (isBitMaskingEnabled(formId)) {
            /* Getting unmapped starting bit no and remaining bits count for given modbus address */
            const [startingBitNo, bitCount] =
                getModbusLastBitPointAndRemainingPoints(
                    formId,
                    selectedDevice,
                    lastModbusAddr
                )

            remainingModbusPoints = bitCount
            /* If bitCount is not 0 then only set start bit no */
            if (bitCount != 0) {
                $(`#${formId} #${bitMaskingBitId}`).val(startingBitNo)
                $(`#${formId} #${bitMaskingBitId}`).attr('min', startingBitNo)
            }
        }

        /* For Double Point  ASDU Type and not to be considered as single point, it requires 2 modbus bit so 1/2 of actual points */
        if (isDoublePoint && !isDoubleAsSingle(formId)) {
            remainingModbusPoints = Math.floor(remainingModbusPoints / 2)
        }

        /** Hiding Double point selection if selected address type is 'Structured' and point is 1
         *  for register when bitmasking is enabled
         *  or coil / input status
         * */
        if ((isRegister && isBitMaskingEnabled(formId)) || !isRegister) {
            toggleSinglePointTypes(
                formId,
                remainingModbusPoints == 1 ? true : false
                // addressType == 1 && remainingModbusPoints == 1 ? true : false
            )
        }

        /* maximum iec104 points that could be mapped where iec104Points is the maximum points allowed for given ASDU type*/
        MAX_ALLOWED_IEC104_POINTS =
            remainingModbusPoints < iec104Points
                ? remainingModbusPoints
                : iec104Points

        /* Setting modbus start address to input textbox value and data attribute for given form id */
        $(`#${formId} #modbusAddress`).attr('data-modbus-addr', lastModbusAddr)
        $(`#${formId} #modbusAddress`).val(lastModbusAddr + 1)
    }

    /* Dividing rows insertion into equal parts to be shown within each column */
    ROWS_PER_COLUMN = Math.ceil(MAX_ALLOWED_IEC104_POINTS / MAX_MAPPING_COLUMNS)

    console.log('MAX_ALLOWED_IEC104_POINTS = ' + MAX_ALLOWED_IEC104_POINTS)
    /* Setting number of points to input textbox value and data attribute for given form id */
    $(`#${pointsId}`).attr('max', MAX_ALLOWED_IEC104_POINTS)
    $(`#${pointsId}`).val(MAX_ALLOWED_IEC104_POINTS)
}

/**
 * Gets first bit no to be mapped in sequence for given modbus address.
 * If bit no is provided for checking then starts from that bit_no and returns
 * next bit no in sequence if that bit_no is mapped
 * @param {*} formId current open formid
 * @param {*} rowid modbus string row id of which bit no is to be found
 * @param {*} inputModbusAddr modbus address on which bit masking is to be done
 * @param {*} checkStartBitNo bit no of given modbus address if available for mapping
 * @returns
 */
function getModbusLastBitPointAndRemainingPoints(
    formId,
    rowid,
    inputModbusAddr,
    checkStartBitNo = null
) {
    let mappedList = [],
        unmappedList = [],
        temp = null,
        tempArr,
        startBitNo,
        remainingPoints
    const slaveType = getSelected104SlaveType(formId)
    const mapid = formId.includes('add') ? -1 : +$(`#${formId} #mapid`).val()
    /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
    const isDoublePoint =
        slaveType >= 4 && slaveType <= 6 && !isDoubleAsSingle(formId)
            ? true
            : false
    const addressType = getSelectedAddressType(formId)

    inSequence = false
    temp = checkStartBitNo
    inputModbusAddr = +inputModbusAddr

    rowid = +rowid

    if (MODBUS_MAPPED_DATA != null) {
        /* Get mapping list of given modbus address from current modbus string row id data if it has mapped data */
        mappedList = sortAscending(
            getKeyByValue(
                MODBUS_MAPPED_DATA.filter(
                    obj =>
                        inputModbusAddr == obj['modbus_addr'] &&
                        rowid == obj['rowid'] &&
                        mapid != obj['mapid']
                ),
                'bit_no'
            )
        )
    }

    /* Returns array of bit nos in consecutive order */

    unmappedList = getConsecutiveArr(
        sortAscending(
            diffArray(
                Array.from({ length: 16 }).map((_, index) => index),
                mappedList
            )
        ),
        formId
    )

    tempArr = unmappedList

    if (checkStartBitNo != null && !mappedList.includes(checkStartBitNo)) {
        /* IF check start bit is not in range or already mapped then start from beginning 0 */
        if (
            !Array.from({ length: 16 })
                .map((_, index) => index)
                .includes(checkStartBitNo)
        ) {
            checkStartBitNo = 0
        }

        // unmappedList =

        unmappedList = getConsecutiveArr(
            sortAscending(
                diffArray(
                    Array.from({ length: 16 }).map((_, index) => index),
                    mappedList
                )
            ),
            formId,
            checkStartBitNo
        )

        // temp = checkStartBitNo

        /* Returns array of bits in sequence starting from checking bit no*/
        // unmappedList = unmappedList.filter((bitNo, index) => {
        //     /* Skips for all bitNo less than checking bit no */
        //     if (bitNo < checkStartBitNo) {
        //         return false
        //     }

        //     /* Returns true if current bit no and bit no to be checked are in consecutive order */

        //     return bitNo == temp++
        // })

        // if (unmappedList.length <= 1) {
        if (isDoublePoint && unmappedList.length <= 1) {
            unmappedList = tempArr
        }
    }

    startBitNo = unmappedList[0]
    remainingPoints = unmappedList.length

    return [startBitNo, remainingPoints]
}

function getModbusLastAddressAndRemainingPoints(
    formId,
    rowid,
    findModbusAddrPoints = null
) {
    let mappedPoints = 0
    let returnModbusAddress = null,
        returnRemainingPoints = 0,
        noModbusAddrFound = true,
        consecutiveDiff = 1
    const slaveType = getSelected104SlaveType(formId)
    let bitMaskingEnabled = isBitMaskingEnabled(formId)
    const rowidData = getModbusPointsByRowId('example1', 0, rowid)
    /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
    const isDoubleAsSingleEnabled = isDoubleAsSingle(formId)
    const isDoublePoint =
        slaveType >= 4 && slaveType <= 6 && !isDoubleAsSingle(formId)
            ? true
            : false
    const mapid = formId.includes('add') ? -1 : +$(`#${formId} #mapid`).val()
    const isRegister = rowidData[2].toLowerCase().includes('register')
        ? true
        : false
    const descriptionId = formId.includes('add') ? 'objslavedesc' : 'eslavedesc'
    const isModbusDataFormat32Bit =
        !rowidData[4].includes('Binary') &&
        !rowidData[4].includes('Signed Int16') &&
        !rowidData[4].includes('Unsigned Int16')

    const description = $(`#${descriptionId}`).val()
    const modbusArrList = getModbusAddressarray(
        +rowidData[5],
        +rowidData[6],
        rowidData[4]
    )
    // const modbusArrList = range(
    //     +rowidData[5],
    //     +rowidData[5] + +rowidData[6] - 1
    // )

    if (isModbusDataFormat32Bit) {
        consecutiveDiff = 2
    }

    let modbusStartAddress =
        findModbusAddrPoints != null &&
        modbusArrList.includes(findModbusAddrPoints)
            ? findModbusAddrPoints
            : +rowidData[5]

    const modbusEndAddress = isModbusDataFormat32Bit
        ? +rowidData[5] + +rowidData[6] * 2 - 1
        : +rowidData[5] + +rowidData[6] - 1

    const availableModbusPoints = +rowidData[6]

    returnModbusAddress = modbusStartAddress
    returnRemainingPoints = bitMaskingEnabled ? 16 : +rowidData[6]

    if (MODBUS_MAPPED_DATA != null) {
        const mappedList = [
            ...new Set(
                getKeyByValue(
                    MODBUS_MAPPED_DATA.filter(obj => {
                        return obj.mapid != mapid
                    }),
                    'modbus_addr'
                )
            ),
        ]

        /* Iterating every modbus address for given row id and searching for its mapping */
        for (
            let index = modbusStartAddress, i = 0;
            index <= modbusEndAddress;
            index++, i++
        ) {
            /* If selected modbus data format is of 32 bit type then skipping higher address that all elements at odd index */
            if (isModbusDataFormat32Bit && i % 2 != 0) {
                continue
            }

            let bitNoExist = false

            /* Getting unmapped list in sequence starting from current modbus address. It will return parameters in consecutive only if only 2 are in consecutive out of 10 unmapped then returns 2 elements.  */
            let t99 = diffArray(modbusArrList, mappedList)
            t99 = sortAscending(diffArray(modbusArrList, mappedList))
            t99 = getConsecutiveArr(
                sortAscending(diffArray(modbusArrList, mappedList)),
                formId,
                null,
                consecutiveDiff
            )
            const unmappedList = getConsecutiveArr(
                sortAscending(diffArray(modbusArrList, mappedList)),
                formId,
                index,
                consecutiveDiff
            )

            /* Get no. of points mapped for a given modbus address. For Single/Double Point returns no. of bit mapped and for others ASDUs returns 1 for given modbus address */
            mappedPoints = MODBUS_MAPPED_DATA.filter(obj => {
                if (obj.modbus_addr == index && obj['mapid'] != mapid) {
                    /* Checking for bit no avaiable in mapped list for given modbus addr */
                    if (obj['bit_no']) {
                        bitNoExist = true
                        // bitMaskingEnabled = true
                    }
                    return true
                }
                return false
            }).length

            /**If Bit Masking is enabled for Holding Register and mapped points for current address is less than 16 (total data bits, as each modbus address comprised of 2-byte data)
             *
             * */
            if (
                (mappedList.length == +rowidData[6] || bitMaskingEnabled) &&
                bitNoExist &&
                mappedPoints != 16
            ) {
                // if (bitMaskingEnabled && bitNoExist && mappedPoints != 16) {
                // if ((bitNoExist && mappedPoints != 16) || bitMaskingEnabled) {
                getKeyByValue(
                    MODBUS_MAPPED_DATA.filter(
                        obj =>
                            obj['modbus_addr'] == rowidData[5] &&
                            obj['mapid'] != mapid
                    ),
                    'bit_no'
                )

                /* modbus address that still has bits to be mapped */
                returnModbusAddress = index

                /* bits remaining after mapping*/
                returnRemainingPoints = 16 - mappedPoints

                /* If ASDU type is single point or if double point as single point or if double point then remaining points mus bt in multiple of 2 */
                if (
                    !isDoublePoint ||
                    !isDoubleAsSingleEnabled ||
                    (isDoublePoint && returnRemainingPoints >= 2)
                    // (isDoublePoint && returnRemainingPoints < 2 && returnRemainingPoints % 2 == 0)
                ) {
                    noModbusAddrFound = false
                    break
                }
            } else if (mappedPoints == 0) {
                /* For Coil Status / Holding Register if current address has no mapping */
                returnModbusAddress = index

                let t1 = availableModbusPoints
                t2 = index - unmappedList[0]
                t3 = mappedList.length

                /* Return unmapped list points same as remaining points for address type Structured */
                returnRemainingPoints = unmappedList.length
                // returnRemainingPoints =
                //     availableModbusPoints -
                //     (index - unmappedList[0]) -
                //     mappedList.length

                // returnRemainingPoints =
                //     availableModbusPoints -
                //     [...new Set(MODBUS_MAPPED_DATA.filter(obj => {
                //         return obj.rowid == rowid
                //     })).length
                noModbusAddrFound = false
                break
            }
        }

        if (noModbusAddrFound) {
            ;[returnModbusAddress, returnRemainingPoints] =
                getModbusLastAddressAndRemainingPoints(formId, rowid)
        }
    } else {
        console.log(':::::::::::::::::::')
        /* Calculating remaing points. Dividing by 2 in case of 32 bit modbus data format */
        let t1 = isModbusDataFormat32Bit
            ? (modbusStartAddress - +rowidData[5]) / 2
            : modbusStartAddress - +rowidData[5]

        returnRemainingPoints = availableModbusPoints - t1
    }
    console.log(returnModbusAddress)
    console.log(returnRemainingPoints)
    // console.log('ModbusPoints : ' + modbusPoints)
    // console.log('Mapped Points :' + mappedPoints)
    // console.log('Remaining Points :' + (modbusPoints - mappedPoints))
    return [returnModbusAddress, returnRemainingPoints]
}

/* filters array and returns elements that are in sequence  */
function getConsecutiveArr(
    dataArr,
    formId,
    startNo = null,
    consecutiveDiff = 1
) {
    const addrType = getSelectedAddressType(formId)
    let consecutiveArr = null
    consecutiveArr = dataArr
    let skipIndex = false

    if (startNo != null) {
        dataArr = dataArr.filter(n => n >= startNo)
    }

    if (addrType == 1) {
        consecutiveArr = []
        consecutiveArr.push(dataArr[0])
        dataArr.slice(1).map(function (n, i) {
            // console.log(
            //     `index: ${i} ,current value : ${n}, previous value : ${dataArr[i]}, skipIndex : ${skipIndex}`
            // )
            if (skipIndex) {
                return
            }

            if (n - dataArr[i] == consecutiveDiff) {
                consecutiveArr.push(n)
            } else {
                skipIndex = true
            }
        })
        // consecutiveArr = consecutiveArr.filter(
        //     (value, index) => index == 0 || differenceAry[index - 1] == 1
        // )
    }
    return consecutiveArr
}

function getLastObjectAddress(formId, findObjectAddrPoints = null) {
    let mappedPoints = 0
    let returnObjectAddress = null,
        unmappedObjAddrList = []

    const slaveType = getSelected104SlaveType(formId)
    const bitMaskingEnabled = isBitMaskingEnabled(formId)
    const rowidData = getModbusPointsByRowId('example1', 0, rowid)
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false
    // let lastObjectAddr = OBJECT_ADDRESS_LIST != null ? OBJECT_ADDRESS_LIST.pop() :

    returnObjectAddress =
        findObjectAddrPoints != null
            ? findObjectAddrPoints
            : +$(`#${objectAddressId}`).attr('data-object-address')

    unmappedObjAddrList = range(
        returnObjectAddress,
        returnObjectAddress + MAX_ALLOWED_IEC104_POINTS - 1
    )

    if (OBJECT_ADDRESS_LIST != null) {
        if (
            unmappedObjAddrList.some(objAddr =>
                OBJECT_ADDRESS_LIST.includes(objAddr)
            )
        ) {
            returnObjectAddress =
                +OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
        }
    }
    console.log(returnObjectAddress)
    return returnObjectAddress
}

function getModbusRemainingPointsCount(formId, rowid) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const slaveType = getSelected104SlaveType(formId)
    const modbusPoints = +$(`#${pointsId}`).attr('data-modbus-points')

    let mappedPoints = 0

    const bitMaskingAvail = isBitMaskingEnabled(formId)

    $(`#example3`)
        .DataTable()
        .rows()
        .every(function (rowIdx, tableLoop, rowLoop) {
            const d = this.data()

            /* Matching rowid with all iec104 mapped rows */
            if (+rowid == +d[1]) {
                /* Adding modbus points for mapped row */
                mappedPoints = mappedPoints + +d[6]
            }
        })

    /**
     * Since Bitmasking set to true maximum allowed points is 16 which is 2-byte length for 1 single address
     *
     */
    if (bitMaskingAvail) {
        return 16
    }

    // console.log('ModbusPoints : ' + modbusPoints)
    // console.log('Mapped Points :' + mappedPoints)
    // console.log('Remaining Points :' + (modbusPoints - mappedPoints))
    return modbusPoints - mappedPoints
}

function getIEC104MaxPointsForSelectedType(formId) {
    const slaveType = +getSelected104SlaveType(formId)
    const addressType = +getSelectedAddressType(formId)
    console.log('@Slave Type : ' + slaveType)
    let iec104Points = 0

    /* Single Point without time tag */
    if (slaveType == 1) {
        /* Structured */
        if (addressType == 1) {
            iec104Points = 127
        } else {
            /* Unstructured */
            iec104Points = 81
        }
    } else if (slaveType == 2) {
        /* single point with cp56time time tag */
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 3) {
        /*single point with cp24time time tag */
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 4) {
        /*double point with out time tag */
        if (addressType == 1) {
            iec104Points = 127
        } else {
            iec104Points = 81
        }
    } else if (slaveType == 5) {
        /*double point with cp56time time tag */
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 6) {
        /*double point with cp24time time tag*/
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 7) {
        /*Mesasurd scaled point with out time tag*/
        if (addressType == 1) {
            iec104Points = 80
        } else {
            iec104Points = 40
        }
    } else if (slaveType == 8) {
        /*Mesasurd scaled point with cp56time time tag*/
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType == 9) {
        /*Mesasurd scaled point with cp24time time tag */
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType == 10) {
        /*Mesasurd short (float) point with out time tag*/
        if (addressType == 1) {
            iec104Points = 48
        } else {
            iec104Points = 30
        }
    } else if (slaveType == 11) {
        /*Mesasurd short (float) point with cp56time time tag*/
        if (addressType == 1) {
            iec104Points = 20
        } else {
            iec104Points = 16
        }
    } else if (slaveType == 12) {
        /*Mesasurd short (float) point with cp24time time tag*/
        if (addressType == 1) {
            iec104Points = 20
        } else {
            iec104Points = 16
        }
    } else if (slaveType == 13) {
        /*Mesasurd normalized point with out time tag*/
        if (addressType == 1) {
            iec104Points = 80
        } else {
            iec104Points = 40
        }
    } else if (slaveType == 14) {
        /*Mesasurd normalized point with cp56time time tag*/
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType == 15) {
        /*Mesasurd normalized point with cp24time time tag*/
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    }
    return iec104Points
}

/**
 *
 * @param {*} formId
 * @param {*} point Point id. 0 - Modbus Point 1 (Single Point /Double Point 0), 1 - Modbus Point 2(Double Point 2), 2 = IEC104 Address input no.
 * @param {*} check checking flag for input textbox
 * @param {*} checkValue input value to be checked
 * @returns
 */
function getNextAddress(
    formId,
    point,
    doublePoint0Val = null,
    checkRowId = null,
    check = false,
    checkValue = null
) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)
    const slaveType = getSelected104SlaveType(formId)
    const slaveDevice = getSelected104SlaveDevice(formId)
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const mapid = formId.includes('add') ? -1 : +$(`#${formId} #mapid`).val()
    /* Returns false if ASDU type is Double point and is not to be considered as Single Point */
    const isDoublePoint =
        slaveType >= 4 && slaveType <= 6 && !isDoubleAsSingle(formId)
            ? true
            : false

    let lastObjectAddress = +$(`#${objectAddressId}`).attr(
        'data-object-address'
    )
    let addedList = [],
        mapppedList = [],
        unmappedList = [],
        modbusData = [],
        res = []

    if (slaveDevice.includes('AI-') || slaveDevice.includes('DI-')) {
        return false
    }
    let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv  div[data-row-id]`)
        .length
        ? $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).length
        : 0

    modbusData = getModbusPointsByRowId('example1', 0, slaveDevice)
    const isRegister = modbusData[2].toLowerCase().includes('register')
        ? true
        : false

    console.log($(`#${formId} div[data-row-id]`).find(`:input:eq(${point})`))

    if (isDoublePoint && doublePoint0Val != null) {
        /* For modbus address in case of register when bit masking is disabled and it is not iec104 point (point = 1) OR coil and not iec104 point (point = 1 for iec104 in case of single point, point = 2 for iec104 in case of double point), address is inserted with incremented by 1, so decrementing by 1 */
        addedList.push(
            (isRegister && !bitMaskingAvail && point != 1) ||
                (!isRegister && (point != 1 || point != 2))
                ? doublePoint0Val - 1
                : doublePoint0Val
        )
    }

    /* If there are no added rows in the unstructured block scope */
    if (totalRows != 0) {
        if (isDoublePoint && point != 2) {
            $(`#${formId} div[data-row-id]`).each((index, ele) => {
                const pt1Val = +$(ele).find(':input:eq(0)').val()
                const pt2Val = +$(ele).find(':input:eq(1)').val()
                const currentRowId = +$(ele).attr('data-row-id')

                if (check && checkRowId == currentRowId) {
                    return
                }
                // /**
                //  * If point is 1 or checking is enabled and
                //  * current iteration row id and row id are same and
                //  * checking input is double point 0 then skip it and add double point 1 input value
                //  **/

                // if (check && checkRowId == currentRowId && point == 0) {
                //     addedList.push(pt1Val)
                //     return
                // }

                // /**
                //  * If checking is enabled and
                //  * current iteration row id and row id are same and
                //  * checking input is double point 1 then skip it and add double point 0 input value
                //  **/
                // if (check && checkRowId == currentRowId && point == 1) {
                //     addedList.push(pt2Val)
                //     return
                // }

                /* For coil only decrementing by 1. Since actual address is used in coil */
                addedList.push(
                    (isRegister && !bitMaskingAvail) || !isRegister
                        ? pt1Val - 1
                        : pt1Val
                )
                addedList.push(
                    (isRegister && !bitMaskingAvail) || !isRegister
                        ? pt2Val - 1
                        : pt2Val
                )

                // console.log($(ele).find(':input:eq(1)'))
                // const p0 =
                // const p1 = $(ele).find(':input:eq(1)').val()
            })
        } else {
            $(`#${formId} div[data-row-id]`)
                .find(`:input:eq(${point})`)
                .each((index, ele) => {
                    const currentRowId = +$(ele)
                        .closest('div[data-row-id]')
                        .attr('data-row-id')

                    /* If checking rowid is given then get added value except current row */
                    if (check && checkRowId == currentRowId) {
                        return
                    }
                    const inputVal = +$(ele).val() //for modbus decrementing by 1
                    addedList.push(
                        (isRegister && !bitMaskingAvail && point != 1) ||
                            (!isRegister &&
                                ((!isDoublePoint && point != 1) ||
                                    (isDoublePoint && point != 2)))
                            ? inputVal - 1
                            : inputVal
                    )
                })
        }
    }
    addedList = sortAscending([...new Set(addedList)])

    /* IEC104 Address checking*/
    /**
     * 1st Condition is to check if selected ASDU Type is Double point then total 3 input (2 modbus point + 1 iec104 )
     * 2nd condition is for other asdu type where there are only 2 points (1 modbus & 1 iec104 address)
     */
    if ((isDoublePoint && point == 2) || (!isDoublePoint && point == 1)) {
        /* If no mapping found then return modbus starting address */
        if (OBJECT_ADDRESS_LIST != null) {
            mapppedList = OBJECT_ADDRESS_LIST
        }

        if (check) {
            /* Checking if input object address is not in range of 0 to 65535 */
            if (checkValue < 1 || checkValue > 65535) {
                /* Returning last added object address incremented by 1 or if not then last object address inserted */
                return addedList.length
                    ? addedList[addedList.length - 1]
                    : lastObjectAddress
            }
            lastObjectAddress = checkValue
        } else if (addedList.length != 0) {
            lastObjectAddress = +$(`#${formId} #modbusIEC104AddrMapDiv`)
                .find(`#iec104_${totalRows}`)
                .val()
        }
        // unmappedList = sortAscending(
        //     diffArray(range(lastObjectAddress, 65535), mapppedList)
        // )
        for (let index = lastObjectAddress; index <= 65535; index++) {
            if (!mapppedList.includes(index) && !addedList.includes(index)) {
                return index
            } else {
                console.error('Object Address is already used')
            }
        }

        // unmappedList = sortAscending(
        //     diffArray(range(lastObjectAddress, 65535), mapppedList)
        // )
    } else {
        /* Modbus Address checking. Decrementing by 1. */
        const inputModbusAddr = +$(`#${formId} #modbusAddress`).val() - 1

        /* BitMasking point checking*/
        if (bitMaskingAvail) {
            /* For checking of double point Value 1 adding double point 0 value */

            /* If no mapping found then return bit 0 */
            if (MODBUS_MAPPED_DATA != null) {
                /* Filtering Modbus json object by selected address and getting mapped bit points */

                mapppedList = sortAscending(
                    getKeyByValue(
                        MODBUS_MAPPED_DATA.filter(
                            obj =>
                                inputModbusAddr == obj['modbus_addr'] &&
                                mapid != obj['mapid']
                        ),
                        'bit_no'
                    )
                )
            }

            /* Getting unmappped list of bits */

            unmappedList = sortAscending(
                diffArray(
                    Array.from({ length: 16 }).map((_, index) => index),
                    mapppedList
                )
            )

            // /* Getting  bits  array remaining to be added */
            // res = sortAscending(diffArray(unmappedList, addedList))

            // /* returning  lowest bit no to be added */
            // return res[0]
        } else {
            /* Normal Coil Status/Register( Not Bitmasking) Checking */
            /* If no mapping found then return modbus starting address */
            if (MODBUS_MAPPED_DATA != null) {
                /* Filtering Modbus json object by selected address and getting mapped unique modbus address points */
                mapppedList = sortAscending([
                    ...new Set(
                        getKeyByValue(
                            MODBUS_MAPPED_DATA.filter(
                                x =>
                                    // inputModbusAddr == x.modbus_addr &&
                                    mapid != x.mapid
                            ),
                            'modbus_addr'
                        )
                    ),
                ])
            }

            /* Getting unmappped list of address by generating address range between modbus start address and start address + points i.e. last address*/
            const modbusEndAddress = +modbusData[5] + +modbusData[6] - 1
            unmappedList = sortAscending(
                diffArray(
                    getModbusAddressarray(
                        +modbusData[5],
                        +modbusData[6],
                        modbusData[4]
                    ),
                    mapppedList
                )
            )
            // unmappedList = sortAscending(
            //     diffArray(range(+modbusData[5], modbusEndAddress), mapppedList)
            // )
        }
    }

    if (check) {
        /* Decrementing the value if it is modbus address in case of register and bit masking is disabled and the textbox validation is not of iec104 (point != 1) OR in case of coil if single point(point = 1)/double point(point = 2) then validation text box must not be of iec104. */
        checkValue =
            (isRegister && !bitMaskingAvail && point != 1) ||
            (!isRegister &&
                ((!isDoublePoint && point != 1) ||
                    (isDoublePoint && point != 2)))
                ? checkValue - 1
                : checkValue

        console.log(
            `==============  | checkValue ${checkValue} ===============`
        )
        console.log(addedList)
        if (
            !mapppedList.includes(checkValue) &&
            !addedList.includes(checkValue) &&
            unmappedList.includes(checkValue)
        ) {
            return (isRegister && !bitMaskingAvail && point != 1) ||
                (!isRegister &&
                    ((!isDoublePoint && point != 1) ||
                        (isDoublePoint && point != 2)))
                ? checkValue + 1
                : checkValue
        } else {
            console.error('Already mapped or added value')
        }
    }

    /* Getting  bits  array remaining to be added */
    res = sortAscending(diffArray(unmappedList, addedList))

    /* returning first value from array to be added. Returns incremented modbus address  for modbus register(if bit masking disable)/coil.*/
    return (isRegister && !bitMaskingAvail) || !isRegister ? res[0] + 1 : res[0]
}

function getAnalogHTMLEle(modbusPoint1Addr, iec104Address, id, formId) {
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="65535" value="${modbusPoint1Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" value="${iec104Address}"  class="slider form-control" placeholder="Enter IEC104 Address" style="width: 60px;" required >
    </div>
    <div>
        <button id="deleteBtn_${id}" data-id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}

function getSinglePointHTMLEle(modbusPoint1Addr, iec104Address, id, formId) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)

    const max = bitMaskingAvail
        ? 15
        : 65535 /* If Bit Masking is enabled then maximum available bit length is 16 (0-15) since Modbus Address has 2-byte values*/
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="${max}" value="${modbusPoint1Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" value="${iec104Address}" class="slider form-control" placeholder="Enter IEC104 Address" style="width: 60px;" required >
    </div>
    <div>
        <button id="deleteBtn_${id}" data-id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}

function getDoublePointHTMLEle(
    modbusPoint1Addr,
    modbusPoint2Addr,
    iec104Address,
    id,
    formId
) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)

    const max = bitMaskingAvail
        ? 15
        : 65535 /* If Bit Masking is enabled then maximum available bit length is 16 (0-15) since Modbus Address has 2-byte values*/
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="${max}" value="${modbusPoint1Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p1_${id}" name="modbus_p1_${id}" min="0" max="${max}" value="${modbusPoint2Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" value="${iec104Address}" class="slider form-control" placeholder="Enter IEC104 Address" style="width: 60px;" required >
    </div>
    <div>
        <button id="deleteBtn_${id}" data-id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}

function getColumnDivHTMLElements(
    id,
    isDoublePoint = false,
    bitMaskingAvailable = false,
    isRegister = false
) {
    let column1Heading = 'Modbus Address',
        column2Heading
    if (isDoublePoint) {
        column1Heading =
            isRegister && bitMaskingAvailable
                ? 'Double Point Bit 0'
                : 'Double Point Coil Address 0'
        column2Heading =
            isRegister && bitMaskingAvailable
                ? 'Double Point Bit 1'
                : 'Double Point Coil Address 1'
    } else if (isRegister && bitMaskingAvailable) {
        column1Heading = 'Single Point Bit'
    } else if (!isRegister) {
        column1Heading = 'Single Point Modbus Address'
    }

    const htmlEle = `<div id="addrMapCol_${id}" data-col-id="${id}" style="display: inline-flex;flex-direction: column;padding: 0px 10px;border-right-style: solid;border-right-width: 2px;"> 
        <div style="display:flex;align-items: center;margin: 10px 0px;">
            <span style="width:60px;margin-left: 15px;font-weight: bold;">${column1Heading}</span>
            ${
                isDoublePoint
                    ? `<span style="width:60px;margin-left: 15px;font-weight: bold;">${column2Heading}</span>`
                    : ''
            }
            <span style="width:60px;margin-left: 15px;font-weight: bold;">IEC104 Address</span>
        </div>
    </div>`
    return htmlEle
}

function isMappingColumnPresent(formId, colId) {
    return $(`#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${colId}`).length
        ? true
        : false
}
