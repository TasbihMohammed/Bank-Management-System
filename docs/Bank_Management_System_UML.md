# Bank_Management_System  — UML Class Diagrams

C++ console banking system (data persisted in `.txt` files). The diagrams below are written in [Mermaid](https://mermaid.js.org/) and render automatically on GitHub.

- [1. Model classes](#1-model-classes)
- [2. Screens inheritance](#2-screens-inheritance)
- [3. Screens navigation](#3-screens-navigation)

Legend: `+` public, `-` private, `#` protected, `$` static.

---

## 1. Model classes

`clsPerson` is the base class of `clsBankClient` and `clsUser`. `clsCurrency` is standalone. `CurrentUser` (declared in `Global.h`) holds the logged-in user and is used by screens to check permissions. Private file-handling helpers (e.g. `_LoadClientsDataFromFile`) are omitted for readability.

```mermaid
classDiagram
    direction TB
    class clsPerson {
        -string _FirstName
        -string _LastName
        -string _Email
        -string _Phone
        +clsPerson(FirstName, LastName, Email, Phone)
        +SetFirstName(string)
        +GetFirstName() string
        +SetLastName(string)
        +GetLastName() string
        +SetEmail(string)
        +GetEmail() string
        +SetPhone(string)
        +GetPhone() string
    }
    class clsBankClient {
        -enMode _Mode
        -string _AccountNumber
        -string _PinCode
        -double _AccountBalance
        -bool _MarkForDelete
        -_Update()
        -_AddNew()
        -_RegisterTransferLog(float, clsBankClient, string)
        +IsEmpty() bool
        +AccountNumber() string
        +FullName() string
        +SetPinCode(string)
        +GetPinCode() string
        +SetAccountBalance(double)
        +GetAccountBalance() double
        +Find(string AccountNumber)$ clsBankClient
        +Find(string AccountNumber, string PinCode)$ clsBankClient
        +IsClientExist(string)$ bool
        +Save() enSaveResults
        +GetAddNewClientObject(string)$ clsBankClient
        +Delete() bool
        +GetClientsList()$ vector~clsBankClient~
        +GetTotalBalances()$ double
        +Deposit(double)
        +Withdraw(double) bool
        +Transfer(double, clsBankClient, string) bool
        +GetTransfersLogList()$ vector~stTrnsferLogRecord~
    }
    class clsUser {
        -enMode _Mode
        -string _UserName
        -string _Password
        -int _Permissions
        -bool _MarkedForDelete
        -_Update()
        -_AddNew()
        +IsEmpty() bool
        +MarkedForDeleted() bool
        +GetUserName() string
        +SetUserName(string)
        +GetPassword() string
        +SetPassword(string)
        +GetPermissions() int
        +SetPermissions(int)
        +FullName() string
        +Find(string UserName)$ clsUser
        +Find(string UserName, string Password)$ clsUser
        +Save() enSaveResults
        +IsUserExist(string)$ bool
        +Delete() bool
        +GetAddNewUserObject(string)$ clsUser
        +GetUsersList()$ vector~clsUser~
        +CheckAccessPermission(enPermissions) bool
        +RegesterLogin()
        +GetLoginRegisterList()$ vector~stLoginRegisterRecord~
    }
    class clsCurrency {
        -enMode _Mode
        -string _Country
        -string _CurrencyCode
        -string _CurrencyName
        -float _Rate
        +IsEmpty() bool
        +Country() string
        +CurrencyCode() string
        +CurrencyName() string
        +UpdateRate(float)
        +Rate() float
        +FindByCode(string)$ clsCurrency
        +FindByCountry(string)$ clsCurrency
        +IsCurrencyExist(string)$ bool
        +GetCurrenciesList()$ vector~clsCurrency~
        +ConvertToUSD(float) float
        +ConvertFromUSD(float) float
        +ConvertCurrencies(float, clsCurrency) float
    }
    class stTrnsferLogRecord {
        <<struct>>
        +string DateTime
        +string SourceAccountNumber
        +string DestinationAccountNumber
        +float Amount
        +float srcBalanceAfter
        +float destBalanceAfter
        +string UserName
    }
    class stLoginRegisterRecord {
        <<struct>>
        +string DateTime
        +string UserName
        +string Password
        +int Permissions
    }
    class enSaveResults {
        <<enumeration>>
        svFaildEmptyObject
        svSucceeded
        svFaildAccountNumberExists
        svFaildUserExists
    }
    class enPermissions {
        <<enumeration>>
        eAll = -1
        pListClients = 1
        pAddNewClient = 2
        pDeleteClient = 4
        pUpdateClients = 8
        pFindClient = 16
        pTranactions = 32
        pManageUsers = 64
        pShowLogInRegister = 128
    }
    class Global {
        <<global>>
        +clsUser CurrentUser
    }
    class clsString {
        <<utility>>
        +Split(string, string)$ vector~string~
        +UpperAllString(string)$ string
        +Trim(string)$ string
    }
    clsPerson <|-- clsBankClient
    clsPerson <|-- clsUser
    clsBankClient ..> stTrnsferLogRecord : returns
    clsUser ..> stLoginRegisterRecord : returns
    clsBankClient ..> enSaveResults
    clsUser ..> enSaveResults
    clsUser ..> enPermissions
    Global --> clsUser : CurrentUser
    clsBankClient ..> clsString
    clsUser ..> clsString
    clsCurrency ..> clsString
```

---

## 2. Screens inheritance

All 25 screens inherit `clsScreen` using `protected` inheritance. Every screen method is `static`, so screens are never instantiated (hence dependencies, not associations). `clsInputValidate` is used by most screens to read input; those edges are omitted for readability.

```mermaid
classDiagram
    direction LR
    class clsScreen {
        #_DrawScreenHeader(string Title, string SubTitle)$
        #CheckAccessRights(enPermissions)$ bool
    }
    class clsInputValidate {
        <<utility>>
        +ReadNumber~T~()$ T
        +ReadNumberBetween~T~(T, T)$ T
        +ReadString()$ string
        +IsNumberBetween~T~(T, T, T)$ bool
        +IsValideDate(clsDate)$ bool
    }
    class clsUtil {
        <<utility>>
        +Tabs(short)$ string
        +EncryptText(string, short)$ string
        +DecryptText(string, short)$ string
    }
    class clsDate {
        +GetSystemDate()$ clsDate
        +DateToString(clsDate)$ string
    }
    clsScreen ..> clsUtil
    clsScreen ..> clsDate
    clsInputValidate ..> clsDate
    clsInputValidate ..> clsUtil
    class clsLoginScreen {
        +ShowLoginScreen()$ bool
    }
    clsScreen <|-- clsLoginScreen
    class clsMainScreen {
        +ShowMainMenu()$
    }
    clsScreen <|-- clsMainScreen
    class clsClientListScreen {
        +ShowClientsList()$
    }
    clsScreen <|-- clsClientListScreen
    class clsAddNewClientScreen {
        +ShowAddNewClientScreen()$
    }
    clsScreen <|-- clsAddNewClientScreen
    class clsDeleteClientScreen {
        +ShowDeleteClientScreen()$
    }
    clsScreen <|-- clsDeleteClientScreen
    class clsUpdateClientScreen {
        +ShowUpdateClientScreen()$
    }
    clsScreen <|-- clsUpdateClientScreen
    class clsFindClientScreen {
        +ShowFindClientScreen()$
    }
    clsScreen <|-- clsFindClientScreen
    class clsTransactionsScreen {
        +ShowTransactionsMenu()$
    }
    clsScreen <|-- clsTransactionsScreen
    class clsDepositScreen {
        +ShowDepositScreen()$
    }
    clsScreen <|-- clsDepositScreen
    class clsWithdrawScreen {
        +ShowWithdrawScreen()$
    }
    clsScreen <|-- clsWithdrawScreen
    class clsTotalBalancesScreen {
        +ShowTotalBalances()$
    }
    clsScreen <|-- clsTotalBalancesScreen
    class clsTransferScreen {
        +ShowTransferScreen()$
    }
    clsScreen <|-- clsTransferScreen
    class clsTransferLogScreen {
        +ShowTransferLogScreen()$
    }
    clsScreen <|-- clsTransferLogScreen
    class clsManageUsersScreen {
        +ShowManageUsersMenu()$
    }
    clsScreen <|-- clsManageUsersScreen
    class clsUsersListScreen {
        +ShowUsersList()$
    }
    clsScreen <|-- clsUsersListScreen
    class clsAddNewUserScreen {
        +ShowAddNewUserScreen()$
    }
    clsScreen <|-- clsAddNewUserScreen
    class clsDeleteUserScreen {
        +ShowDeleteUserScreen()$
    }
    clsScreen <|-- clsDeleteUserScreen
    class clsUpdateUserScreen {
        +ShowUpdateUserScreen()$
    }
    clsScreen <|-- clsUpdateUserScreen
    class clsFindUserScreen {
        +ShowFindUserScreen()$
    }
    clsScreen <|-- clsFindUserScreen
    class clsLoginRegesterScreen {
        +ShowLoginRegisterScreen()$
    }
    clsScreen <|-- clsLoginRegesterScreen
    class clsCurrencyExchangeMainScreen {
        +ShowCurrenciesMenu()$
    }
    clsScreen <|-- clsCurrencyExchangeMainScreen
    class clsCurrenciesListScreen {
        +ShowCurrenciesListScreen()$
    }
    clsScreen <|-- clsCurrenciesListScreen
    class clsFindCurrencyScreen {
        +ShowFindCurrencyScreen()$
    }
    clsScreen <|-- clsFindCurrencyScreen
    class clsUpdateCurrencyRateScreen {
        +ShowUpdateCurrencyRateScreen()$
    }
    clsScreen <|-- clsUpdateCurrencyRateScreen
    class clsCurrencyCalculatorScreen {
        +ShowCurrencyCalculatorScreen()$
    }
    clsScreen <|-- clsCurrencyCalculatorScreen
```

---

## 3. Screens navigation

Flow: `clsLoginScreen` → `clsMainScreen` → sub-menus (Transactions, Manage Users, Currency Exchange) → action screens.

```mermaid
classDiagram
    direction TB
    clsLoginScreen ..> clsMainScreen : opens
    clsLoginScreen ..> clsUser : validates
    clsMainScreen ..> clsClientListScreen
    clsMainScreen ..> clsAddNewClientScreen
    clsMainScreen ..> clsDeleteClientScreen
    clsMainScreen ..> clsUpdateClientScreen
    clsMainScreen ..> clsFindClientScreen
    clsMainScreen ..> clsLoginRegesterScreen
    clsMainScreen ..> clsTransactionsScreen
    clsMainScreen ..> clsManageUsersScreen
    clsMainScreen ..> clsCurrencyExchangeMainScreen
    clsTransactionsScreen ..> clsDepositScreen
    clsTransactionsScreen ..> clsWithdrawScreen
    clsTransactionsScreen ..> clsTotalBalancesScreen
    clsTransactionsScreen ..> clsTransferScreen
    clsTransactionsScreen ..> clsTransferLogScreen
    clsManageUsersScreen ..> clsUsersListScreen
    clsManageUsersScreen ..> clsAddNewUserScreen
    clsManageUsersScreen ..> clsDeleteUserScreen
    clsManageUsersScreen ..> clsUpdateUserScreen
    clsManageUsersScreen ..> clsFindUserScreen
    clsCurrencyExchangeMainScreen ..> clsCurrenciesListScreen
    clsCurrencyExchangeMainScreen ..> clsFindCurrencyScreen
    clsCurrencyExchangeMainScreen ..> clsUpdateCurrencyRateScreen
    clsCurrencyExchangeMainScreen ..> clsCurrencyCalculatorScreen
```
