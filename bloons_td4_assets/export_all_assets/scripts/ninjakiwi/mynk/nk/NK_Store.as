package ninjakiwi.mynk.nk
{
   import ninjakiwi.mynk.*;
   
   public class NK_Store implements IStore
   {
      
      private var _login:LoginSystem;
      
      public function NK_Store(param1:LoginSystem)
      {
         super();
         this._login = param1;
      }
      
      public function showItem(param1:*) : void
      {
         this._login.remote.call("showItem",param1);
      }
      
      public function showItems(param1:Array) : void
      {
         this._login.remote.call("showItems",param1);
      }
      
      public function showStore(param1:Boolean = false) : void
      {
         this._login.remote.call("showStoreShop",param1);
      }
      
      public function showSpecials() : void
      {
         this._login.remote.call("showSpecials");
      }
      
      public function getItemInfo(param1:Array = null) : Array
      {
         return this._login.remote.call("getItemInfo",param1);
      }
   }
}

