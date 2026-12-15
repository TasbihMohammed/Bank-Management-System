## 3. Screens navigation

Flow: `clsLoginScreen` → `clsMainScreen` → sub-menus (Transactions, Manage Users, Currency Exchange) → action screens.

The navigation is split into 5 diagrams so each one stays readable.

| # | Diagram | Screens |
|---|---------|---------|
| 3.1 | Overview | Login, Main, sub-menus |
| 3.2 | Main menu direct screens | 6 |
| 3.3 | Transactions | 5 |
| 3.4 | Manage Users | 5 |
| 3.5 | Currency Exchange | 4 |

---

### 3.1 Overview

```mermaid
flowchart TB
    clsLoginScreen["clsLoginScreen<br/><small>entry point</small>"] -->|opens| clsMainScreen["clsMainScreen<br/><small>main menu</small>"]
    clsLoginScreen -.->|validates| clsUser["clsUser"]

    clsMainScreen --> Direct["Direct screens<br/><small>see 3.2</small>"]
    clsMainScreen --> clsTransactionsScreen["clsTransactionsScreen<br/><small>see 3.3</small>"]
    clsMainScreen --> clsManageUsersScreen["clsManageUsersScreen<br/><small>see 3.4</small>"]
    clsMainScreen --> clsCurrencyExchangeMainScreen["clsCurrencyExchangeMainScreen<br/><small>see 3.5</small>"]

    classDef entry fill:#eeeeee,stroke:#5e5e5e,color:#2c2c2c;
    classDef sub fill:#e1f5ee,stroke:#0f6e56,color:#04342c;
    classDef direct fill:#eeedfe,stroke:#534ab7,color:#26215c;
    class clsLoginScreen,clsMainScreen,clsUser entry;
    class clsTransactionsScreen,clsManageUsersScreen,clsCurrencyExchangeMainScreen sub;
    class Direct direct;
```

---

### 3.2 Main menu direct screens

```mermaid
flowchart LR
    clsMainScreen["clsMainScreen"] --> clsClientListScreen
    clsMainScreen --> clsAddNewClientScreen
    clsMainScreen --> clsDeleteClientScreen
    clsMainScreen --> clsUpdateClientScreen
    clsMainScreen --> clsFindClientScreen
    clsMainScreen --> clsLoginRegesterScreen

    classDef entry fill:#eeeeee,stroke:#5e5e5e,color:#2c2c2c;
    classDef direct fill:#eeedfe,stroke:#534ab7,color:#26215c;
    class clsMainScreen entry;
    class clsClientListScreen,clsAddNewClientScreen,clsDeleteClientScreen,clsUpdateClientScreen,clsFindClientScreen,clsLoginRegesterScreen direct;
```

---

### 3.3 Transactions

```mermaid
flowchart LR
    clsTransactionsScreen["clsTransactionsScreen"] --> clsDepositScreen
    clsTransactionsScreen --> clsWithdrawScreen
    clsTransactionsScreen --> clsTotalBalancesScreen
    clsTransactionsScreen --> clsTransferScreen
    clsTransactionsScreen --> clsTransferLogScreen

    classDef sub fill:#e1f5ee,stroke:#0f6e56,color:#04342c;
    class clsTransactionsScreen,clsDepositScreen,clsWithdrawScreen,clsTotalBalancesScreen,clsTransferScreen,clsTransferLogScreen sub;
```

---

### 3.4 Manage Users

```mermaid
flowchart LR
    clsManageUsersScreen["clsManageUsersScreen"] --> clsUsersListScreen
    clsManageUsersScreen --> clsAddNewUserScreen
    clsManageUsersScreen --> clsDeleteUserScreen
    clsManageUsersScreen --> clsUpdateUserScreen
    clsManageUsersScreen --> clsFindUserScreen

    classDef sub fill:#e1f5ee,stroke:#0f6e56,color:#04342c;
    class clsManageUsersScreen,clsUsersListScreen,clsAddNewUserScreen,clsDeleteUserScreen,clsUpdateUserScreen,clsFindUserScreen sub;
```

---

### 3.5 Currency Exchange

```mermaid
flowchart LR
    clsCurrencyExchangeMainScreen["clsCurrencyExchangeMainScreen"] --> clsCurrenciesListScreen
    clsCurrencyExchangeMainScreen --> clsFindCurrencyScreen
    clsCurrencyExchangeMainScreen --> clsUpdateCurrencyRateScreen
    clsCurrencyExchangeMainScreen --> clsCurrencyCalculatorScreen

    classDef sub fill:#e1f5ee,stroke:#0f6e56,color:#04342c;
    class clsCurrencyExchangeMainScreen,clsCurrenciesListScreen,clsFindCurrencyScreen,clsUpdateCurrencyRateScreen,clsCurrencyCalculatorScreen sub;
```
