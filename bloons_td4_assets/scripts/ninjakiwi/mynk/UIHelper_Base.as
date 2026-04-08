package ninjakiwi.mynk
{
   import flash.events.EventDispatcher;
   
   public class UIHelper_Base extends EventDispatcher
   {
      
      public function UIHelper_Base()
      {
         super();
      }
      
      public function get SHOW_MAIN_MENU() : String
      {
         return "showMainMenu";
      }
      
      public function get SHOW_LOGIN_OPTIONS() : String
      {
         return "showLoginOptions";
      }
   }
}

