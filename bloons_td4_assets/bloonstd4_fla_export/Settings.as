package
{
   public class Settings
   {
      
      public static const GAME_NAME:String = "BTD4";
      
      public static const PUBLISH_YEAR:String = "2012";
      
      public static const STAGE_WIDTH:Number = 640;
      
      public static const STAGE_HEIGHT:Number = 640;
      
      public static const TEST_MODE:Boolean = false;
      
      public static var SHOW_SPLASH:Boolean = true;
      
      public static var VERBOSE_TRACE:Boolean = false;
      
      public static var MOCHI_SERVICES_ENABLE:Boolean = false;
      
      public static var MOCHI_AD_ENABLE:Boolean = true;
      
      public static const DOMAIN_LOCK_TO:Array = ["ninjakiwi.com","ninjakiwifiles.com","7k7k suck dog penises"];
      
      public static const DOMAIN_LOCK_EXCLUDE:Array = [];
      
      if(TEST_MODE)
      {
         SHOW_SPLASH = false;
         VERBOSE_TRACE = true;
         MOCHI_SERVICES_ENABLE = true;
         MOCHI_AD_ENABLE = true;
      }
      
      public function Settings()
      {
         super();
      }
   }
}

